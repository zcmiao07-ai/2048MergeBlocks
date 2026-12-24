#pragma once
#ifndef CLASSES_GAME_DATA_H_
#define CLASSES_GAME_DATA_H_

#include <array>


constexpr int kBoardSize = 5;
constexpr int kMinBoardSize = 3;
constexpr int kInvalidCell = -1;
class GameData {
public:
	static void setBoardSize(int size);
	static int getBoardSize();
	using Board = std::array<std::array<int, kBoardSize>, kBoardSize>;

	GameData();
	~GameData() = default;
	void reset();
	int getCell(int row, int col) const;
	bool setCell(int row, int col, int value);

	int getScore() const;
	void setScore(int value);
	void addScore(int value);

	bool isWon() const;
	void setWon(bool won);
	const Board& board() const;
	void setBoard(const Board& board);
	static bool isValidPosition(int row, int col);

private:
	Board board_;
	int score_;
	bool won_;
};

#endif
