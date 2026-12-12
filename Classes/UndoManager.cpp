#include "UndoManager.h"

void UndoManager::push(const Snapshot& snapshot) {
    _history.push_back(snapshot);

    if ((int)_history.size() > kMaxHistory) {
        _history.erase(_history.begin());
    }
}

bool UndoManager::undo(Snapshot& snapshot) {
    if (_history.empty()) {
        return false;
    }
    snapshot = _history.back();
    _history.pop_back();
    return true;
}

bool UndoManager::canUndo() const {
    return !_history.empty();
}

void UndoManager::clear() {
    _history.clear();
}
