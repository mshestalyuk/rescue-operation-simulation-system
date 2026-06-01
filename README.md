# System symulacji akcji ratunkowej — Emergency Rescue Simulation

A console C++ simulation in which rescue units (fire brigade, ambulance, police)
respond in real time to crisis events (fires, accidents, floods) on a city map.
Each step the system generates events, queues them by urgency, and dispatches the
most appropriate available unit based on distance and resources.

The codebase is organised with **Domain-Driven Design (DDD)** and uses the three
design patterns required by the project card — **Observer, Strategy, Command** —
plus a **priority queue** for urgency ordering and a clearly marked seam for the
**graph-based routing (Dijkstra/A\*)** extension.

> This is a **skeleton**: the architecture is complete and it builds and runs, but
> it is meant to be extended (see *Extension points* at the end). Logic is kept
> deliberately simple so each piece is easy to read and replace.

---

## Quick start

You need a C++17 compiler (g++ ≥ 9 / clang ≥ 10 / MSVC 2019+) and CMake ≥ 3.16.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
./build/rescue-sim          # Windows: build\Debug\rescue-sim.exe
```

You should see a per-tick ASCII map, a live event log, and a final summary with a
full dispatch log. The run is deterministic for a given `seed` (see
`src/application/SimulationConfig.hpp`).

---

## How one simulation step works

`SimulationEngine::tick()` advances the whole world by one step in four ordered
phases. The order matters and is explained in the engine's header comment.

1. **Generation** — the `IncidentGenerator` may produce a new incident; an
   `IncidentReported` event is published.
2. **Movement** — units that are `EnRoute` travel one tick; on arrival they switch
   to `OnScene`, the incident moves to `InProgress`, and `UnitArrivedOnScene` fires
   (this is where *response time* is measured).
3. **Resolution** — `OnScene` units burn down the incident's remaining work; a
   finished incident becomes `Resolved`, its units are freed, and
   `IncidentResolved` fires.
4. **Dispatch** — every incident still needing help is pushed into a
   `std::priority_queue` (most urgent first) and the **Strategy** picks a unit,
   which a **Command** then actually dispatches.

Dispatch runs last so units freed in phase 3 can be reused immediately, and so a
unit dispatched this tick only starts travelling next tick.

---

## Architecture (DDD layers)

Dependencies point **inwards only**: `presentation` and `infrastructure` depend on
`application`, which depends on `domain`. The domain depends on nothing. This is
what makes parts swappable without touching the core.

```
src/
├── main.cpp                      Composition root (wires everything together)
│
├── domain/                       ← the core. Pure logic, no I/O, no frameworks.
│   ├── common/
│   │   └── DomainEvent.hpp            base class for all domain events
│   ├── model/
│   │   ├── shared/
│   │   │   ├── Location.hpp           Value Object (map coordinate + distance)
│   │   │   └── Priority.hpp           Value Object (urgency level, ordered)
│   │   ├── incident/
│   │   │   ├── Incident.{hpp,cpp}     AGGREGATE ROOT (guards its lifecycle)
│   │   │   ├── IncidentId.hpp         strongly-typed id (Value Object)
│   │   │   ├── IncidentType.hpp       Fire / Accident / Flood
│   │   │   └── IncidentStatus.hpp     Reported→Dispatched→InProgress→Resolved
│   │   └── unit/
│   │       ├── RescueUnit.{hpp,cpp}   AGGREGATE ROOT
│   │       ├── UnitId.hpp             strongly-typed id (Value Object)
│   │       ├── UnitType.hpp           FireBrigade / Ambulance / Police
│   │       └── UnitStatus.hpp         Available→EnRoute→OnScene
│   ├── events/                       concrete domain events (the Observer messages)
│   │   ├── IncidentReported.hpp
│   │   ├── UnitDispatched.hpp
│   │   ├── UnitArrivedOnScene.hpp
│   │   └── IncidentResolved.hpp
│   ├── services/
│   │   ├── DispatchStrategy.hpp       ★ STRATEGY interface
│   │   ├── NearestAvailableStrategy.hpp   concrete strategy (closest unit)
│   │   ├── FirstAvailableStrategy.hpp     concrete strategy (naive baseline)
│   │   ├── RoutingService.hpp        travel-time interface (graph extension seam)
│   │   ├── IncidentGenerator.hpp     "the world" interface
│   │   └── UnitRequirement.hpp       rule: incident type → required unit type
│   └── repositories/                 REPOSITORY interfaces (ports)
│       ├── IncidentRepository.hpp
│       └── RescueUnitRepository.hpp
│
├── application/                  ← use-case orchestration. Knows the domain only.
│   ├── SimulationEngine.{hpp,cpp}    the four-phase tick loop
│   ├── SimulationConfig.hpp          map size, tick count, RNG seed
│   ├── StatisticsCollector.{hpp,cpp} ★ OBSERVER that builds run statistics
│   ├── events/
│   │   ├── IEventSubscriber.hpp      ★ OBSERVER interface
│   │   └── EventBus.{hpp,cpp}        ★ OBSERVER subject / publisher
│   └── commands/
│       ├── ICommand.hpp             ★ COMMAND interface
│       ├── DispatchUnitCommand.{hpp,cpp}  concrete command
│       └── CommandDispatcher.hpp    invoker + audit log
│
├── infrastructure/               ← concrete adapters. Implements domain ports.
│   ├── persistence/
│   │   ├── InMemoryIncidentRepository.{hpp,cpp}
│   │   └── InMemoryRescueUnitRepository.{hpp,cpp}
│   ├── generation/
│   │   └── RandomIncidentGenerator.{hpp,cpp}   seeded random world
│   └── routing/
│       └── StraightLineRouting.hpp  simple router (replace with Dijkstra/A*)
│
└── presentation/                 ← I/O only.
    └── ConsoleView.{hpp,cpp}      ★ OBSERVER: map + live event log + report
```

---

## Where the required patterns live

| Requirement (project card)      | Where it is in the code                                                                 |
|---------------------------------|------------------------------------------------------------------------------------------|
| **Observer**                    | `application/events/EventBus` (subject) + `IEventSubscriber` (observer). Concrete observers: `StatisticsCollector`, `presentation/ConsoleView`. Messages: `domain/events/*`. |
| **Strategy**                    | `domain/services/DispatchStrategy` interface, with `NearestAvailableStrategy` and `FirstAvailableStrategy`. The engine holds it as a reference and never knows the concrete type. |
| **Command**                     | `application/commands/ICommand` + `DispatchUnitCommand`. `CommandDispatcher` runs commands and keeps the dispatch log used in the final report. |
| **Priority queue** (kolejka priorytetowa) | `SimulationEngine::dispatchPhase()` builds a `std::priority_queue` of incidents ordered by `Priority`, so urgent calls get a unit first. |
| **Graph** (Dijkstra/A\*)        | `domain/services/RoutingService` is the seam. `StraightLineRouting` is the trivial default; a graph-based `CityMap` + Dijkstra/A\* would implement the same interface (see below). |

The ★ markers in the directory tree above point to the same spots.

---

## Object-oriented design notes

- **Rich domain model.** `Incident` and `RescueUnit` are not data bags — they own
  their behaviour. You never set `status` from outside; you call methods like
  `assignUnit()`, `arrive()`, `resolve()` that *guard* the lifecycle and throw if a
  transition is illegal. Logic lives with the data (encapsulation).
- **Program to interfaces.** The engine depends on `DispatchStrategy`,
  `RoutingService`, `IncidentGenerator`, and the repository interfaces — never on
  concrete classes. Concretes are chosen once, in `main.cpp` (dependency
  injection). This is the Dependency Inversion Principle in action.
- **Value Objects vs Entities.** `Location`, `Priority`, `IncidentId`, `UnitId` are
  immutable and compared by value. `Incident`/`RescueUnit` are entities with
  identity. Strongly-typed ids mean the compiler stops you passing a `UnitId` where
  an `IncidentId` is expected.

### A note on the repositories (a deliberate simplification)

The in-memory repositories store aggregates as `std::shared_ptr` and hand the same
pointer back to callers, so changes made through an aggregate's methods are
immediately visible everywhere. "Pure" DDD would load a fresh copy and require an
explicit `save()` to persist changes. The shared-pointer approach is easier to read
and perfectly fine for an in-memory simulation; swapping in a database-backed
repository later would naturally move it to the load/modify/save style.

---

## Changing behaviour

**Swap the dispatch strategy** — edit one line in `src/main.cpp`:

```cpp
domain::NearestAvailableStrategy strategy;   // closest unit
// domain::FirstAvailableStrategy strategy;  // first free unit (naive)
```

Run twice and compare the "Avg response time" in the summary to see the strategy
matter.

**Tune the run** — edit `src/application/SimulationConfig.hpp` (map size, number of
ticks, RNG seed, spawn rate).

**Change the initial fleet** — edit `seedFleet()` in `src/main.cpp`.

---

## Domain glossary (ubiquitous language, EN ↔ PL)

The code uses English identifiers; this maps them to the Polish terms from the
project card so the two line up.

| English (code)     | Polski (karta projektu)        |
|--------------------|--------------------------------|
| Incident           | Zdarzenie kryzysowe            |
| RescueUnit         | Jednostka ratunkowa            |
| Fire brigade       | Straż pożarna                  |
| Ambulance          | Pogotowie                      |
| Police             | Policja                        |
| Fire / Accident / Flood | Pożar / Wypadek / Powódź  |
| Dispatch           | Dysponowanie / wysłanie jednostki |
| Priority           | Priorytet                      |
| Priority queue     | Kolejka priorytetowa           |
| Response time      | Czas reakcji                   |
| Tick (step)        | Krok symulacji                 |

---

## Extension points (the "funkcjonalności dodatkowe")

Each optional feature from the project card has a natural home in this structure:

1. **Graph routing — Dijkstra / A\*.** Add a `CityMap` graph and a
   `DijkstraRouting`/`AStarRouting` class implementing `domain::services::RoutingService`.
   Inject it in `main.cpp` instead of `StraightLineRouting`. Nothing else changes.
2. **Weather system.** Add a domain service that modifies incident generation or
   travel times; subscribe it to the `EventBus` or pass it to the engine.
3. **Save / load simulation state.** Add new repository implementations (e.g.
   file/JSON-backed) behind the existing repository interfaces.
4. **Graphical UI (SFML/SDL).** Write an `SfmlView` implementing
   `application::IEventSubscriber` (like `ConsoleView`) and subscribe it to the
   `EventBus`; add a render call in the loop. The domain stays untouched.
5. **Multiple required units per incident.** Change `UnitRequirement` to return a
   set of `UnitType`s and have `dispatchPhase()` satisfy each — see the comment in
   `domain/services/UnitRequirement.hpp`.
6. **More dispatch strategies.** Add classes implementing `DispatchStrategy`
   (e.g. "fewest units in flight", "shortest ETA via the real router").

---

## Sample output (abridged)

```
=== TICK 2 ===  active incidents: 1 | units available: 5/6
+--------------------+
|....................|
|..f..............a..|
...
|...........W........|
...
+--------------------+
  . [t=3] REPORTED   INC-2 FIRE at (17,5) [LOW]
  . [t=3] ARRIVED    UNIT-5 at INC-1 (response 1t)
  . [t=3] DISPATCHED UNIT-2 (FIRE_BRIGADE) -> INC-2, ETA 2t

========== SIMULATION SUMMARY ==========
Incidents reported  : 18
Incidents resolved  : 14
Avg response time   : 3.71 ticks
Avg resolution time : 6.43 ticks
```
