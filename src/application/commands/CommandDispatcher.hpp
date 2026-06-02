#pragma once
#include "application/commands/ICommand.hpp"

#include <string>
#include <vector>

namespace rescue::application {

// ---------------------------------------------------------------------------
// CommandDispatcher ("invoker" in the Command pattern)
// ---------------------------------------------------------------------------
// Runs commands and keeps a history of their descriptions. The history is what
// makes the Command pattern pay off here: a full audit log of every dispatch
// decision, for the end-of-run report. (A future version could keep the
// command objects themselves to support undo / replay.)
// ---------------------------------------------------------------------------
class CommandDispatcher {
public:
    void dispatch(ICommand& command) {
        command.execute();
        log_.push_back(command.describe());
    }

    const std::vector<std::string>& history() const { return log_; }

private:
    std::vector<std::string> log_;
};

} // namespace rescue::application
