#include "mainwindow.h"

#include "gtest/gtest.h"

#include <QApplication>
#include <QBuffer>
#include <QDataStream>
#include <QPoint>

std::unique_ptr< MineSweeperWindow > createTestWindow(int r = 9, int c = 9, int m = 10)
{
	auto window = std::make_unique< MineSweeperWindow >(false, true, nullptr);
	window->resetGame(r, c, m);
	return window;
}

TEST(CellTest, DefaultConstructor)
{
	Cell cell;
	ASSERT_FALSE(cell.mine_);
	ASSERT_FALSE(cell.reveal_);
	ASSERT_FALSE(cell.hasFlag_);
	ASSERT_EQ(cell.mineCount_, 0);
	ASSERT_EQ(cell.button, nullptr);
}

TEST(CellTest, Serialization)
{
	Cell originalCell;
	originalCell.mine_ = true;
	originalCell.reveal_ = false;
	originalCell.hasFlag_ = true;
	originalCell.mineCount_ = 3;

	QByteArray byteArray;
	QBuffer buffer(&byteArray);
	buffer.open(QIODevice::WriteOnly);
	QDataStream out(&buffer);
	out << originalCell;
	buffer.close();

	Cell deserializedCell;
	buffer.setBuffer(&byteArray);
	buffer.open(QIODevice::ReadOnly);
	QDataStream in(&buffer);
	in >> deserializedCell;
	buffer.close();

	ASSERT_EQ(originalCell.mine_, deserializedCell.mine_);
	ASSERT_EQ(originalCell.reveal_, deserializedCell.reveal_);
	ASSERT_EQ(originalCell.hasFlag_, deserializedCell.hasFlag_);
	ASSERT_EQ(originalCell.mineCount_, deserializedCell.mineCount_);
	ASSERT_EQ(deserializedCell.button, nullptr);
}

TEST(GameStateTest, Serialization)
{
	GameState originalState;
	originalState.rows = 8;
	originalState.cols = 8;
	originalState.mines = 10;
	originalState.timeElapsed = 100;
	originalState.flagsPlaced = 2;
	originalState.gameActive = true;
	originalState.firstClick = false;
	originalState.boardData.resize(originalState.rows);
	for (int i = 0; i < originalState.rows; ++i)
	{
		originalState.boardData[i].resize(originalState.cols);
		if (i == 0 && (i % 2 == 0))
		{
			originalState.boardData[i][0].mine_ = true;
			originalState.boardData[i][0].mineCount_ = 1;
		}
	}

	QByteArray byteArray;
	QBuffer buffer(&byteArray);
	buffer.open(QIODevice::WriteOnly);
	QDataStream out(&buffer);
	out << originalState;
	buffer.close();

	GameState deserializedState;
	buffer.setBuffer(&byteArray);
	buffer.open(QIODevice::ReadOnly);
	QDataStream in(&buffer);
	in >> deserializedState;
	buffer.close();

	ASSERT_EQ(originalState.rows, deserializedState.rows);
	ASSERT_EQ(originalState.cols, deserializedState.cols);
	ASSERT_EQ(originalState.mines, deserializedState.mines);
	ASSERT_EQ(originalState.timeElapsed, deserializedState.timeElapsed);
	ASSERT_EQ(originalState.flagsPlaced, deserializedState.flagsPlaced);
	ASSERT_EQ(originalState.gameActive, deserializedState.gameActive);
	ASSERT_EQ(originalState.firstClick, deserializedState.firstClick);
	ASSERT_EQ(originalState.boardData.size(), deserializedState.boardData.size());
	if (!originalState.boardData.isEmpty())
	{
		ASSERT_EQ(originalState.boardData[0].size(), deserializedState.boardData[0].size());
		ASSERT_EQ(originalState.boardData[0][0].mine_, deserializedState.boardData[0][0].mine_);
		ASSERT_EQ(originalState.boardData[0][0].mineCount_, deserializedState.boardData[0][0].mineCount_);
	}
}

class MineSweeperLogicTest : public ::testing::Test
{
  protected:
	std::unique_ptr< MineSweeperWindow > window;

	QVector< QVector< Cell > >& getBoard(MineSweeperWindow* w) { return w->board; }
	int& getRows(MineSweeperWindow* w) { return w->rows; }
	int& getCols(MineSweeperWindow* w) { return w->cols; }
	int& getMines(MineSweeperWindow* w) { return w->mines; }
	bool& getGameActive(MineSweeperWindow* w) { return w->gameActive; }
	bool& getFirstClick(MineSweeperWindow* w) { return w->firstClick; }
	int& getFlagPlaced(MineSweeperWindow* w) { return w->flagPlaced; }

	void callSetBoard(MineSweeperWindow* w) { w->setBoard(); }
	void callPlaceMinesEnsuringSafe(MineSweeperWindow* w, int r, int c) { w->placeMinesEnsuringSafe(r, c); }
	void callCalcMinesAround(MineSweeperWindow* w) { w->calcMinesAround(); }
	void callRevealCell(MineSweeperWindow* w, int r, int c) { w->revealCell(r, c); }
	void callCheckResult(MineSweeperWindow* w) { w->checkResult(); }

	void SetUp() override { window = std::make_unique< MineSweeperWindow >(false, true); }

	void TearDown() override {}

	void setupCustomBoard(int r, int c, int numMines, const std::vector< std::string >& layout)
	{
		getRows(window.get()) = r;
		getCols(window.get()) = c;
		getMines(window.get()) = numMines;
		getFlagPlaced(window.get()) = 0;
		getFirstClick(window.get()) = false;
		getGameActive(window.get()) = true;

		callSetBoard(window.get());

		QVector< QVector< Cell > >& board_ref = getBoard(window.get());
		ASSERT_EQ(board_ref.size(), r);
		for (int i = 0; i < r; ++i)
			ASSERT_EQ(board_ref[i].size(), c);

		int actualMines = 0;
		for (int i = 0; i < r; ++i)
		{
			for (int j = 0; j < c; ++j)
			{
				board_ref[i][j].mine_ = (layout[i][j] == 'M');
				if (board_ref[i][j].mine_)
					actualMines++;
				board_ref[i][j].reveal_ = (layout[i][j] == 'R');
				board_ref[i][j].hasFlag_ = (layout[i][j] == 'F');
			}
		}
		callCalcMinesAround(window.get());
	}

	void callGameResult(MineSweeperWindow* w, bool exodus) { w->gameResult(exodus); }
};

TEST_F(MineSweeperLogicTest, BoardInitialization)
{
	getRows(window.get()) = 5;
	getCols(window.get()) = 5;
	callSetBoard(window.get());
	QVector< QVector< Cell > >& board_ref = getBoard(window.get());

	ASSERT_EQ(board_ref.size(), 5);
	ASSERT_FALSE(board_ref.isEmpty());
	ASSERT_EQ(board_ref[0].size(), 5);

	for (int i = 0; i < 5; ++i)
	{
		for (int j = 0; j < 5; ++j)
		{
			ASSERT_FALSE(board_ref[i][j].mine_);
			ASSERT_FALSE(board_ref[i][j].reveal_);
			ASSERT_FALSE(board_ref[i][j].hasFlag_);
			ASSERT_EQ(board_ref[i][j].mineCount_, 0);
		}
	}
}

TEST_F(MineSweeperLogicTest, PlaceMinesEnsuringSafeClick)
{
	getRows(window.get()) = 9;
	getCols(window.get()) = 9;
	getMines(window.get()) = 10;
	callSetBoard(window.get());

	int safeRow = 3, safeCol = 3;
	callPlaceMinesEnsuringSafe(window.get(), safeRow, safeCol);
	QVector< QVector< Cell > >& board_ref = getBoard(window.get());

	ASSERT_FALSE(board_ref[safeRow][safeCol].mine_) << "Safe click cell should not contain a mine.";

	int mineCount = 0;
	for (int i = 0; i < getRows(window.get()); ++i)
	{
		for (int j = 0; j < getCols(window.get()); ++j)
		{
			if (board_ref[i][j].mine_)
			{
				mineCount++;
			}
		}
	}
	ASSERT_EQ(mineCount, getMines(window.get())) << "Number of placed mines is incorrect.";
}

TEST_F(MineSweeperLogicTest, CalculateMinesAround)
{
	std::vector< std::string > layout = { "...", ".M.", "..." };
	setupCustomBoard(3, 3, 1, layout);
	QVector< QVector< Cell > >& board_ref = getBoard(window.get());

	ASSERT_EQ(board_ref[0][0].mineCount_, 1);
	ASSERT_EQ(board_ref[0][1].mineCount_, 1);
	ASSERT_EQ(board_ref[0][2].mineCount_, 1);
	ASSERT_EQ(board_ref[1][0].mineCount_, 1);
	ASSERT_TRUE(board_ref[1][1].mine_);
	ASSERT_EQ(board_ref[1][2].mineCount_, 1);
	ASSERT_EQ(board_ref[2][0].mineCount_, 1);
	ASSERT_EQ(board_ref[2][1].mineCount_, 1);
	ASSERT_EQ(board_ref[2][2].mineCount_, 1);

	std::vector< std::string > layout2 = { "MM", "M." };
	setupCustomBoard(2, 2, 3, layout2);
	QVector< QVector< Cell > >& board_ref2 = getBoard(window.get());
	ASSERT_EQ(board_ref2[1][1].mineCount_, 3);
}

TEST_F(MineSweeperLogicTest, RevealCellMine)
{
	std::vector< std::string > layout = { "M." };
	setupCustomBoard(1, 2, 1, layout);
	getGameActive(window.get()) = true;
	getFirstClick(window.get()) = false;

	getBoard(window.get())[0][0].reveal_ = true;
	callGameResult(window.get(), false);

	ASSERT_FALSE(getGameActive(window.get())) << "Game should be inactive after hitting a mine.";
}

TEST_F(MineSweeperLogicTest, RevealCellEmptyAndFloodFill)
{
    std::vector<std::string> layout_first = {"...", "...", "M.."};
    setupCustomBoard(3, 3, 1, layout_first);
    QVector<QVector<Cell>> &board_first_ref = getBoard(window.get());
    callRevealCell(window.get(), 0, 2);
    ASSERT_TRUE(board_first_ref[0][2].reveal_);
    ASSERT_TRUE(board_first_ref[0][1].reveal_);

    std::vector<std::string> layout_second_for_flood = {"....", ".M..", "....", "...."};
    setupCustomBoard(4, 4, 1, layout_second_for_flood);
    QVector<QVector<Cell>> &board_second_ref = getBoard(window.get());
    callRevealCell(window.get(), 0, 0);
    ASSERT_TRUE(board_second_ref[0][0].reveal_);
    ASSERT_FALSE(board_second_ref[0][1].reveal_);


    std::vector<std::string> layout_clear_flood = {"...", "...", "..M"};
        setupCustomBoard(3, 3, 1, layout_clear_flood);
        QVector<QVector<Cell>> &board_to_check = getBoard(window.get());

        ASSERT_EQ(board_to_check[0][0].mineCount_, 0);

        callRevealCell(window.get(), 0, 0);

        ASSERT_TRUE(board_to_check[0][0].reveal_);
        ASSERT_TRUE(board_to_check[0][1].reveal_);
        ASSERT_TRUE(board_to_check[0][2].reveal_);
        ASSERT_TRUE(board_to_check[1][0].reveal_);
        ASSERT_TRUE(board_to_check[1][1].reveal_);
        ASSERT_EQ(board_to_check[1][1].mineCount_, 1);
        ASSERT_TRUE(board_to_check[2][0].reveal_);
        ASSERT_TRUE(board_to_check[2][1].reveal_);
        ASSERT_EQ(board_to_check[2][1].mineCount_, 1);

        ASSERT_TRUE(board_to_check[1][2].reveal_);
        ASSERT_EQ(board_to_check[1][2].mineCount_, 1);

        ASSERT_FALSE(board_to_check[2][2].reveal_);
        ASSERT_TRUE(board_to_check[2][2].mine_);
}

TEST_F(MineSweeperLogicTest, Flagging)
{
	getRows(window.get()) = 3;
	getCols(window.get()) = 3;
	getMines(window.get()) = 1;
	callSetBoard(window.get());
	QVector< QVector< Cell > >& board_ref = getBoard(window.get());
	getFlagPlaced(window.get()) = 0;
	getGameActive(window.get()) = true;

	int r = 0, c = 0;
	ASSERT_FALSE(board_ref[r][c].hasFlag_);
	ASSERT_EQ(getFlagPlaced(window.get()), 0);

	board_ref[r][c].hasFlag_ = !board_ref[r][c].hasFlag_;
	if (board_ref[r][c].hasFlag_)
		getFlagPlaced(window.get())++;
	else
		getFlagPlaced(window.get())--;

	ASSERT_TRUE(board_ref[r][c].hasFlag_);
	ASSERT_EQ(getFlagPlaced(window.get()), 1);

	board_ref[r][c].hasFlag_ = !board_ref[r][c].hasFlag_;
	if (board_ref[r][c].hasFlag_)
		getFlagPlaced(window.get())++;
	else
		getFlagPlaced(window.get())--;

	ASSERT_FALSE(board_ref[r][c].hasFlag_);
	ASSERT_EQ(getFlagPlaced(window.get()), 0);

	board_ref[r][c].hasFlag_ = true;
	callRevealCell(window.get(), r, c);
	ASSERT_FALSE(board_ref[r][c].reveal_) << "Flagged cell should not be revealed.";
}

TEST_F(MineSweeperLogicTest, CheckWinCondition)
{
	std::vector< std::string > layout = { ".R", "MR" };
	setupCustomBoard(2, 2, 1, layout);
	QVector< QVector< Cell > >& board_ref = getBoard(window.get());

	ASSERT_FALSE(board_ref[0][0].reveal_);
	getGameActive(window.get()) = true;

	callRevealCell(window.get(), 0, 0);
	ASSERT_TRUE(board_ref[0][0].reveal_);

	callCheckResult(window.get());
	ASSERT_FALSE(getGameActive(window.get())) << "Game should be inactive after winning.";
}

int main(int argc, char** argv)
{
	QApplication app(argc, argv);
	::testing::InitGoogleTest(&argc, argv);
	return RUN_ALL_TESTS();
}
