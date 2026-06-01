#pragma once
#include <string>

namespace rescue::application {

// ===========================================================================
// ICommand  --  COMMAND PATTERN (required by the spec)
// ===========================================================================
// A Command turns "an action to perform" into an object. This decouples the
// thing that decides an action should happen (the engine's dispatch phase)
// from the thing that knows how to carry it out, and it makes actions:
//   * loggable   (describe())
//   * queueable  (store now, run later)
//   * undoable   (add an undo() in a future iteration)
//
// Here the main concrete command is DispatchUnitCommand.
// ===========================================================================
class ICommand {
public:
    virtual ~ICommand() = default;

    // Perform the action.
    virtual void execute() = 0;

    // One-line, human-readable description (for the command log / report).
    virtual std::string describe() const = 0;
};

} // namespace rescue::application
