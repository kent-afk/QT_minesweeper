#pragma once
#include "includes.h"
struct Cell
{
	bool mine_ = false;
	bool reveal_ = false;
	bool hasFlag_ = false;
	int mineCount_ = 0;
	QPushButton *button = nullptr;

	friend QDataStream &operator<<(QDataStream &out, const Cell &cell);
	friend QDataStream &operator>>(QDataStream &in, Cell &cell);
};

struct GameState
{
	int rows;
	int cols;
	int mines;
	int timeElapsed;
	int flagsPlaced;
	bool gameActive;
	bool firstClick;
	QVector< QVector< Cell > > boardData;

	friend QDataStream &operator<<(QDataStream &out, const GameState &state);
	friend QDataStream &operator>>(QDataStream &in, GameState &state);
};

class MineSweeperWindow : public QMainWindow
{
  private:
	Q_OBJECT	// позволяет классу объявлять свои сигналы и слоты и использовать систему мета-объектов Qt
		friend class MineSweeperLogicTest;
	void setBoard();
	void placeMines();	  // BFS
	void calcMinesAround();
	void revealCell(int r, int c);
	void revealCellAround(int r, int c);
	void updButton(int r, int c);
	void gameResult(bool exodus);
	void checkResult();
	bool eventFilter(QObject *watched, QEvent *event) override;	   // rb click
	void placeMinesEnsuringSafe(int r0, int c0);

	QString getAutoSaveFilePath() const;
	void saveAutoSave();
	bool tryLoadAutoSaveOnStartup();

	QString getQuickSaveFilePath() const;

	GameState getCurrentGameState() const;
	void restoreGameState(const GameState &state);
	void createActions();
	void createMenus();
	void createToolbars();
	QString autoSaveFileName = "autosave.dat";
	QString quickSaveFileName = "quicksave.dat";

	QMenu *fileMenu;
	QMenu *gameMenu;

	QToolBar *fileToolBar;
	QToolBar *gameToolBar;

	QAction *newGameAct;
	QAction *saveGameAct;
	QAction *loadGameAct;
	QAction *quickSaveAct;
	QAction *quickLoadAct;
	QAction *exitAct;

	QMenu *debugMenu = nullptr;

	void updateAllButton();

	int rows = 9, cols = 9;
	int mines = 15;
	QVector< QVector< Cell > > board;
	QGridLayout *gridLayout;
	QWidget *mainWidget;

	QLabel *statusLabel;
	QLabel *minesCount;
	QLabel *timerLabel;
	QPushButton *resetButton;
	QTimer *gameTimer;
	int timeElapsed;

	bool firstClick;	// safe first click
	bool gameActive;
	int flagPlaced;
	bool debugModeEnabled = false;
	QAction *peekAct = nullptr;

	QPushButton *_lastRightClickedButton = nullptr;

	bool m_testMode;

  protected:
	void closeEvent(QCloseEvent *event) override;

  public:
	explicit MineSweeperWindow(bool debugMode = false, bool testMode = false, QWidget *parent = nullptr);
	~MineSweeperWindow();
	void resetGame(int newRows, int newCols, int newMines);
  private slots:								 // naming priv func for readable
	void L_clickOnCell();						 // reveal
	void R_clickOnCell(QPushButton *_button);	 // flag
	void togglePeek(bool checked);
	void resetGame();
	void updTime();
	void saveGame();
	void loadGame();
	void quickSaveGame();
	void quickLoadGame();
	void newGameSettings();
};
