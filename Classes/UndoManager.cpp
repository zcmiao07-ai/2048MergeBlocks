#include "UndoManager.h"

void UndoManager::push(const GameState& state) {
    _history.push_back(state);

    // 超过上限就丢掉最老的一条
    if ((int)_history.size() > kMaxHistory) {
        _history.erase(_history.begin());
    }
}

bool UndoManager::undo(GameState& state) {
    if (_history.empty()) {
        return false;
    }
    state = _history.back();
    _history.pop_back();
    return true;
}

bool UndoManager::canUndo() const {
    return !_history.empty();
}

void UndoManager::clear() {
    _history.clear();
}
