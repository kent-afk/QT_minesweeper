#include "mainwindow.h"

#include "settings.h"
MineSweeperWindow::MineSweeperWindow(bool debugMode, bool testMode, QWidget *parent) :
	QMainWindow(parent), rows(9), cols(9), mines(15), timeElapsed(0), firstClick(true), gameActive(false),
	flagPlaced(0), debugModeEnabled(debugMode), m_testMode(testMode)
{
	mainWidget = new QWidget(this);
	setCentralWidget(mainWidget);
	createActions();
	createMenus();
	createToolbars();
	QVBoxLayout *mainLayout = new QVBoxLayout(mainWidget);
	QHBoxLayout *infoLayout = new QHBoxLayout();

	minesCount = new QLabel(this);
	timerLabel = new QLabel("Время: ", this);
	resetButton = new QPushButton("Новая игра", this);
	connect(resetButton, &QPushButton::clicked, this, &MineSweeperWindow::newGameSettings);

	infoLayout->addWidget(minesCount);
	infoLayout->addStretch();
	infoLayout->addWidget(timerLabel);
	infoLayout->addStretch();
	infoLayout->addWidget(resetButton);

	gridLayout = new QGridLayout();
	gridLayout->setSpacing(2);	  // отступ

	statusLabel = new QLabel("Начать игру: ", this);
	statusLabel->setAlignment(Qt::AlignCenter);	   // смещение в центр

	mainLayout->addLayout(infoLayout);
	mainLayout->addLayout(gridLayout);
	mainLayout->addWidget(statusLabel);

	gameTimer = new QTimer(this);
	connect(gameTimer, &QTimer::timeout, this, &MineSweeperWindow::updTime);

	if (!tryLoadAutoSaveOnStartup())
	{
		resetGame();
	}

	setWindowTitle("MINESWEEPER BY ME");
	resize(cols * 30 + 50, rows * 30 + 100);	// start wind size;
}

void MineSweeperWindow::createActions()
{
	newGameAct = new QAction(QIcon::fromTheme("document-new"), tr("&Новая игра..."), this);
	newGameAct->setShortcuts(QKeySequence::New);
	newGameAct->setStatusTip(tr("Начать новую игру с настройками"));
	connect(newGameAct, &QAction::triggered, this, &MineSweeperWindow::newGameSettings);	// или promptNewGameSettings

	saveGameAct = new QAction(QIcon::fromTheme("document-save"), tr("&Сохранить игру..."), this);
	saveGameAct->setShortcuts(QKeySequence::Save);
	saveGameAct->setStatusTip(tr("Сохранить текущую игру в файл"));
	connect(saveGameAct, &QAction::triggered, this, &MineSweeperWindow::saveGame);

	loadGameAct = new QAction(QIcon::fromTheme("document-open"), tr("&Загрузить игру..."), this);
	loadGameAct->setShortcuts(QKeySequence::Open);
	loadGameAct->setStatusTip(tr("Загрузить игру из файла"));
	connect(loadGameAct, &QAction::triggered, this, &MineSweeperWindow::loadGame);

	quickSaveAct = new QAction(tr("Быстрое сохранение"), this);
	quickSaveAct->setShortcut(Qt::Key_F5);
	quickSaveAct->setStatusTip(tr("Сохранить игру в слот быстрого сохранения"));
	connect(quickSaveAct, &QAction::triggered, this, &MineSweeperWindow::quickSaveGame);

	quickLoadAct = new QAction(tr("Быстрая загрузка"), this);
	quickLoadAct->setShortcut(Qt::Key_F9);
	quickLoadAct->setStatusTip(tr("Загрузить игру из слота быстрого сохранения"));
	connect(quickLoadAct, &QAction::triggered, this, &MineSweeperWindow::quickLoadGame);

	exitAct = new QAction(tr("В&ыход"), this);
	exitAct->setShortcuts(QKeySequence::Quit);
	exitAct->setStatusTip(tr("Выйти из приложения"));
	connect(exitAct, &QAction::triggered, this, &QWidget::close);

	if (this->debugModeEnabled)
	{
		peekAct = new QAction(tr("Подглядеть мины"), this);
		peekAct->setCheckable(true);
		peekAct->setChecked(false);
		peekAct->setStatusTip(tr("Временно показать/скрыть расположение мин"));
		connect(peekAct, &QAction::toggled, this, &MineSweeperWindow::togglePeek);
	}
}

void MineSweeperWindow::createMenus()
{
	fileMenu = menuBar()->addMenu(tr("&Файл"));
	fileMenu->addAction(newGameAct);
	fileMenu->addAction(saveGameAct);
	fileMenu->addAction(loadGameAct);
	fileMenu->addSeparator();
	fileMenu->addAction(quickSaveAct);
	fileMenu->addAction(quickLoadAct);
	fileMenu->addSeparator();
	fileMenu->addAction(exitAct);

	if (this->debugModeEnabled && peekAct)
	{
		debugMenu = menuBar()->addMenu(tr("Отладка"));
		debugMenu->addAction(peekAct);
	}
}

void MineSweeperWindow::createToolbars()
{
	fileToolBar = addToolBar(tr("Файл"));
	fileToolBar->addAction(newGameAct);
	fileToolBar->addAction(saveGameAct);
	fileToolBar->addAction(loadGameAct);
}

GameState MineSweeperWindow::getCurrentGameState() const
{
	GameState state;
	state.rows = this->rows;
	state.cols = this->cols;
	state.mines = this->mines;
	state.timeElapsed = this->timeElapsed;
	state.flagsPlaced = this->flagPlaced;
	state.gameActive = this->gameActive;
	state.firstClick = this->firstClick;

	state.boardData.resize(this->rows);
	for (int r = 0; r < this->rows; ++r)
	{
		state.boardData[r].resize(this->cols);
		for (int c = 0; c < this->cols; ++c)
		{
			state.boardData[r][c] = this->board[r][c];
		}
	}
	return state;
}

void MineSweeperWindow::restoreGameState(const GameState &state)
{
	qDebug() << "Restoring game state...";
	for (int i = 0; i < board.size(); i++)
	{
		for (int j = 0; j < board[i].size(); j++)
		{
			if (board[i][j].button)
			{
				gridLayout->removeWidget(board[i][j].button);
				delete board[i][j].button;
				board[i][j].button = nullptr;
			}
		}
	}
	QLayoutItem *item;
	while ((item = gridLayout->takeAt(0)) != nullptr)
	{
		if (item->widget())
			delete item->widget();
		delete item;
	}

	this->rows = state.rows;
	this->cols = state.cols;
	this->mines = state.mines;
	this->timeElapsed = state.timeElapsed;
	this->flagPlaced = state.flagsPlaced;
	this->gameActive = state.gameActive;
	this->firstClick = state.firstClick;

	timerLabel->setText(QString("Время: %1").arg(this->timeElapsed));
	minesCount->setText(QString("Мин : %1").arg(this->mines - this->flagPlaced));
	statusLabel->setText(gameActive ? "Игра продолжается..." : (firstClick ? "Игра загружена, сделайте ход" : "Игра загружена (завершена)"));

	if (this->gameActive && !this->firstClick && !this->gameTimer->isActive())
	{
		this->gameTimer->start(1000);
	}
	else if (!this->gameActive && this->gameTimer->isActive())
	{
		this->gameTimer->stop();
	}

	this->board = state.boardData;

	for (int r_idx = 0; r_idx < this->rows; ++r_idx)
	{
		for (int c_idx = 0; c_idx < this->cols; ++c_idx)
		{
			QPushButton *pButton = new QPushButton(this);
			pButton->setFixedSize(30, 30);
			pButton->setFont(QFont("Arial", 10, QFont::Bold));
			pButton->setProperty("row", r_idx);
			pButton->setProperty("col", c_idx);

			connect(pButton, &QPushButton::clicked, this, &MineSweeperWindow::L_clickOnCell);
			pButton->installEventFilter(this);

			gridLayout->addWidget(pButton, r_idx, c_idx);
			this->board[r_idx][c_idx].button = pButton;
			updButton(r_idx, c_idx);
		}
	}
	resize(this->cols * 30 + 50, this->rows * 30 + 120);
}

void MineSweeperWindow::saveGame()
{
	if (!gameActive && timeElapsed == 0 && firstClick)
	{
		QMessageBox::information(this, tr("Сохранение игры"), tr("Нет активной игры для сохранения."));
		return;
	}
	QString fileName =
		QFileDialog::getSaveFileName(this, tr("Сохранить игру"), QDir::homePath(), tr("Файлы сохранений Сапёра (*.msav);;Все файлы (*)"));

	if (fileName.isEmpty())
		return;

	QFile file(fileName);
	if (!file.open(QIODevice::WriteOnly))
	{
		QMessageBox::warning(this, tr("Невозможно сохранить файл"), file.errorString());
		return;
	}
	QDataStream out(&file);
	out.setVersion(QDataStream::Qt_5_6);
	out << getCurrentGameState();
	file.close();
	statusBar()->showMessage(tr("Игра сохранена в %1").arg(QDir::toNativeSeparators(fileName)), 3000);
}

MineSweeperWindow::~MineSweeperWindow() {}

void MineSweeperWindow::loadGame()
{
	QString fileName =
		QFileDialog::getOpenFileName(this, tr("Загрузить игру"), QDir::homePath(), tr("Файлы сохранений Сапёра (*.msav);;Все файлы (*)"));

	if (fileName.isEmpty())
		return;

	QFile file(fileName);
	if (!file.open(QIODevice::ReadOnly))
	{
		QMessageBox::warning(this, tr("Невозможно открыть файл"), file.errorString());
		return;
	}
	QDataStream in(&file);
	in.setVersion(QDataStream::Qt_5_4);
	GameState loadedState;
	in >> loadedState;
	file.close();

	if (in.status() != QDataStream::Ok)
	{
		QMessageBox::critical(this, tr("Ошибка загрузки"), tr("Не удалось прочитать данные из файла сохранения."));
		return;
	}
	if (loadedState.rows <= 0 || loadedState.cols <= 0 || loadedState.boardData.isEmpty() ||
		loadedState.boardData.size() != loadedState.rows || loadedState.boardData[0].size() != loadedState.cols)
	{
		QMessageBox::critical(this, tr("Ошибка загрузки"), tr("Файл сохранения поврежден или имеет неверный формат."));
		return;
	}

	restoreGameState(loadedState);
	statusBar()->showMessage(tr("Игра загружена из %1").arg(QDir::toNativeSeparators(fileName)), 3000);
}

void MineSweeperWindow::quickSaveGame()
{
	if (!gameActive && timeElapsed == 0 && firstClick)
	{
		statusBar()->showMessage(tr("Нет активной игры для быстрого сохранения."), 2000);
		return;
	}
	QString filePath = getQuickSaveFilePath();
	QFile file(filePath);
	if (!file.open(QIODevice::WriteOnly))
	{
		QMessageBox::warning(this, tr("Быстрое сохранение"), tr("Не удалось сохранить игру: %1").arg(file.errorString()));
		return;
	}
	QDataStream out(&file);
	out.setVersion(QDataStream::Qt_5_4);
	out << getCurrentGameState();
	file.close();
	statusBar()->showMessage(tr("Игра быстро сохранена!"), 2000);
}

void MineSweeperWindow::quickLoadGame()
{
	QString filePath = getQuickSaveFilePath();
	QFile file(filePath);
	if (!file.exists() || !file.open(QIODevice::ReadOnly))
	{
		statusBar()->showMessage(tr("Файл быстрого сохранения не найден или не может быть открыт."), 2000);
		return;
	}
	QDataStream in(&file);
	in.setVersion(QDataStream::Qt_5_4);
	GameState loadedState;
	in >> loadedState;
	file.close();

	if (in.status() != QDataStream::Ok)
	{
		QMessageBox::critical(this, tr("Ошибка быстрой загрузки"), tr("Не удалось прочитать данные."));
		return;
	}
	if (loadedState.rows <= 0 || loadedState.cols <= 0 || loadedState.boardData.isEmpty() ||
		loadedState.boardData.size() != loadedState.rows || loadedState.boardData[0].size() != loadedState.cols)
	{
		QMessageBox::critical(this, tr("Ошибка быстрой загрузки"), tr("Файл быстрого сохранения поврежден или имеет неверный формат."));
		return;
	}
	restoreGameState(loadedState);
	statusBar()->showMessage(tr("Игра загружена из быстрого сохранения!"), 2000);
}

void MineSweeperWindow::resetGame()
{
	for (int i = 0; i < board.size(); i++)
	{	 // not size_t cuz inline int
		for (int j = 0; j < board[i].size(); j++)
		{
			if (board[i][j].button)
			{
				gridLayout->removeWidget(board[i][j].button);
				delete board[i][j].button;
				board[i][j].button = nullptr;
			}
		}
	}
	board.clear();
	firstClick = true;
	gameActive = true;
	flagPlaced = 0;
	timeElapsed = 0;
	timerLabel->setText("Время: 0");

	statusLabel->setText("Хорошей игры");

	minesCount->setText(QString("Мин : %1").arg(this->mines));

	if (gameTimer->isActive())
	{
		gameTimer->stop();
	}

	setBoard();

	calcMinesAround();

	for (int r = 0; r < rows; r++)
	{
		for (int c = 0; c < cols; c++)
		{
			QPushButton *button = new QPushButton(this);
			button->setFixedSize(30, 30);
			button->setFont(QFont("Arial", 10, QFont::Bold));
			button->setProperty("row", r);
			button->setProperty("col", c);

			connect(button, &QPushButton::clicked, this, &MineSweeperWindow::L_clickOnCell);
			button->installEventFilter(this);

			gridLayout->addWidget(button, r, c);

			board[r][c].button = button;
			updButton(r, c);	// skrito
		}
	}
}

void MineSweeperWindow::togglePeek(bool checked)
{
	Q_UNUSED(checked);
	if (!this->debugModeEnabled || !this->peekAct)
		return;
	qDebug() << "Toggle Peek action triggered. New state for peekAct:" << peekAct->isChecked();
	updateAllButton();
}

void MineSweeperWindow::R_clickOnCell(QPushButton *button)
{
	if (!gameActive || !button)
		return;

	int r = button->property("row").toInt();
	int c = button->property("col").toInt();

	if (board[r][c].reveal_)
		return;

	board[r][c].hasFlag_ = !board[r][c].hasFlag_;
	if (board[r][c].hasFlag_)
		flagPlaced++;
	else
		flagPlaced--;

	minesCount->setText(QString("Мин: %1").arg(mines - flagPlaced));
	updButton(r, c);
}

bool MineSweeperWindow::eventFilter(QObject *seen, QEvent *event)
{
	if (event->type() == QEvent::MouseButtonPress)
	{
		QMouseEvent *mouseEvent = (QMouseEvent *)event;
		QPushButton *button = qobject_cast< QPushButton * >(seen);
		if (button && mouseEvent->button() == Qt::RightButton)
		{
			_lastRightClickedButton = button;
			R_clickOnCell(_lastRightClickedButton);
			_lastRightClickedButton = nullptr;

			return true;
		}
	}
	return QMainWindow::eventFilter(seen, event);
}

void MineSweeperWindow::revealCell(int r, int c)
{
	if (r < 0 || r >= rows || c < 0 || c >= cols || board[r][c].reveal_ || board[r][c].hasFlag_)
	{
		return;
	}

	board[r][c].reveal_ = true;
	updButton(r, c);
	if (board[r][c].mine_ || board[r][c].mineCount_ > 0)
	{
		return;
	}

	// BFS
	QQueue< QPoint > cellsToProcess;
	cellsToProcess.enqueue(QPoint(r, c));

	while (!cellsToProcess.isEmpty())
	{
		QPoint currentPos = cellsToProcess.dequeue();
		int curR = currentPos.x();
		int curC = currentPos.y();

		for (int dr = -1; dr <= 1; ++dr)
		{
			for (int dc = -1; dc <= 1; ++dc)
			{
				if (dr == 0 && dc == 0)
					continue;

				int nr = curR + dr;
				int nc = curC + dc;

				if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && !board[nr][nc].reveal_ && !board[nr][nc].hasFlag_)
				{
					board[nr][nc].reveal_ = true;
					updButton(nr, nc);

					if (board[nr][nc].mineCount_ == 0 && !board[nr][nc].mine_)
					{
						cellsToProcess.enqueue(QPoint(nr, nc));
					}
				}
			}
		}
	}
}

void MineSweeperWindow::placeMinesEnsuringSafe(int r0, int c0)
{
	for (int r_idx = 0; r_idx < rows; ++r_idx)
	{
		for (int c_idx = 0; c_idx < cols; ++c_idx)
		{
			board[r_idx][c_idx].mine_ = false;
		}
	}

	int minesToPlace = this->mines;
	QRandomGenerator *generator = QRandomGenerator::global();

	for (int i = 0; i < minesToPlace; ++i)
	{
		int r, c;
		do
		{
			r = generator->bounded(rows);
			c = generator->bounded(cols);
		} while ((r == r0 && c == c0) || board[r][c].mine_);
		board[r][c].mine_ = true;
	}
}

void MineSweeperWindow::L_clickOnCell()
{
	if (!gameActive)
		return;

	QPushButton *button = qobject_cast< QPushButton * >(sender());
	if (!button)
		return;

	int r = button->property("row").toInt();
	int c = button->property("col").toInt();

	if (board[r][c].reveal_ || board[r][c].hasFlag_)
		return;

	if (firstClick)
	{
		placeMinesEnsuringSafe(r, c);
		calcMinesAround();
		firstClick = false;
		if (!gameTimer->isActive())
			gameTimer->start(1000);
	}

	if (board[r][c].mine_)
	{
		gameResult(false);
	}
	else
	{
		revealCell(r, c);
	}

	if (gameActive)
	{
		checkResult();
	}
}

void MineSweeperWindow::setBoard()
{
	board.resize(rows);
	for (int i = 0; i < rows; i++)
	{
		board[i].resize(cols);
		for (int c = 0; c < cols; c++)
		{
			board[i][c] = Cell();
		}
	}
}

void MineSweeperWindow::placeMines()
{
	int minesToPlace = mines;
	QRandomGenerator *generator = QRandomGenerator::global();

	while (minesToPlace > 0)
	{
		int r = generator->bounded(rows);
		int c = generator->bounded(cols);

		if (!board[r][c].mine_)
		{
			board[r][c].mine_ = true;
			minesToPlace--;
		}
	}
}

void MineSweeperWindow::calcMinesAround()
{
	for (int r = 0; r < rows; ++r)
	{
		for (int c = 0; c < cols; ++c)
		{
			if (board[r][c].mine_)
				continue;

			int count = 0;
			for (int dr = -1; dr <= 1; ++dr)
			{
				for (int dc = -1; dc <= 1; ++dc)
				{
					if (dr == 0 && dc == 0)
						continue;
					int nr = r + dr;
					int nc = c + dc;
					if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && board[nr][nc].mine_)
					{
						count++;
					}
				}
			}
			board[r][c].mineCount_ = count;
		}
	}
}

void MineSweeperWindow::updButton(int r, int c)
{
	QPushButton *button = board[r][c].button;
	if (!button)
		return;

	if (board[r][c].reveal_)
	{
		button->setEnabled(false);
		button->setStyleSheet("");
		if (board[r][c].mine_)
		{
			button->setText("💣");
			button->setStyleSheet("background-color: red; color: black;");
		}
		else if (board[r][c].mineCount_ > 0)
		{
			button->setText(QString::number(board[r][c].mineCount_));
			switch (board[r][c].mineCount_)
			{
			case 1:
				button->setStyleSheet("color: blue;");
				break;
			case 2:
				button->setStyleSheet("color: green;");
				break;
			case 3:
				button->setStyleSheet("color: red;");
				break;
			case 4:
				button->setStyleSheet("color: darkblue;");
				break;
			case 5:
				button->setStyleSheet("color: brown;");
				break;
			default:
				button->setStyleSheet("color: black;");
				break;
			}
		}
		else
		{
			button->setText("");
		}
	}
	else if (board[r][c].hasFlag_)
	{
		button->setText("🚩");
		button->setStyleSheet("background-color: lightgray; color: red;");
	}
	else
	{
		if (this->debugModeEnabled && board[r][c].mine_)
		{
			button->setText("💣");
			button->setStyleSheet("color: gray;");
		}
		else
		{
			button->setText("");
			button->setStyleSheet("");
		}
		button->setEnabled(true);
	}
}

void MineSweeperWindow::gameResult(bool exodus)
{
	gameActive = false;
	gameTimer->stop();

	for (int r = 0; r < rows; ++r)
	{
		for (int c = 0; c < cols; ++c)
		{
			if (board[r][c].mine_ && !exodus)
			{
				board[r][c].reveal_ = true;
			}
			if (board[r][c].mine_ && exodus && !board[r][c].hasFlag_)
			{
				board[r][c].hasFlag_ = true;
			}
			updButton(r, c);
			if (board[r][c].button)
			{
				board[r][c].button->setEnabled(false);
			}
		}
	}

	if (!m_testMode)
	{
		if (exodus)
		{
			QMessageBox::information(this, "Победа!", "Поздравляем, вы разминировали поле!");
		}
		else
		{
			QMessageBox::information(this, "Проигрыш", "Вы подорвались на мине!");
		}
	}
	else
	{
		qDebug() << "Game result (test mode): " << (exodus ? "Win" : "Loss");
	}
}

void MineSweeperWindow::checkResult()
{
	if (!gameActive)
		return;

	int revealedCount = 0;
	for (int r = 0; r < rows; ++r)
	{
		for (int c = 0; c < cols; ++c)
		{
			if (board[r][c].reveal_ && !board[r][c].mine_)
			{
				revealedCount++;
			}
		}
	}

	if (revealedCount == (rows * cols - mines))
	{
		gameResult(true);
	}
}

void MineSweeperWindow::updTime()
{
	if (gameActive)
	{
		timeElapsed++;
		timerLabel->setText(QString("Время: %1").arg(timeElapsed));
	}
}

void MineSweeperWindow::updateAllButton()
{
	for (int r = 0; r < rows; ++r)
	{
		for (int c = 0; c < cols; ++c)
		{
			if (board.size() > r && board[r].size() > c)
			{
				updButton(r, c);
			}
		}
	}
}

void MineSweeperWindow::resetGame(int newRows, int newCols, int newMines)
{
	this->rows = newRows;
	this->cols = newCols;
	this->mines = newMines;

	for (int i = 0; i < board.size(); i++)
	{
		for (int j = 0; j < board[i].size(); j++)
		{
			if (board[i][j].button)
			{
				gridLayout->removeWidget(board[i][j].button);
				delete board[i][j].button;
				board[i][j].button = nullptr;
			}
		}
	}
	QLayoutItem *item;
	while ((item = gridLayout->takeAt(0)) != nullptr)
	{
		if (item->widget())
		{
			delete item->widget();
		}
		delete item;
	}
	board.clear();

	firstClick = true;
	gameActive = true;
	flagPlaced = 0;
	timeElapsed = 0;
	timerLabel->setText("Время: 0");
	statusLabel->setText("Хорошей игры!");
	minesCount->setText(QString("Мин : %1").arg(this->mines));

	if (gameTimer->isActive())
	{
		gameTimer->stop();
	}

	setBoard();

	for (int r = 0; r < this->rows; r++)
	{
		for (int c = 0; c < this->cols; c++)
		{
			QPushButton *pButton = new QPushButton(this);
			pButton->setFixedSize(30, 30);
			pButton->setFont(QFont("Arial", 10, QFont::Bold));
			pButton->setProperty("row", r);
			pButton->setProperty("col", c);

			connect(pButton, &QPushButton::clicked, this, &MineSweeperWindow::L_clickOnCell);
			pButton->installEventFilter(this);

			gridLayout->addWidget(pButton, r, c);

			board[r][c].button = pButton;
			updButton(r, c);
		}
	}
	adjustSize();
}

void MineSweeperWindow::newGameSettings()
{
	SettingsDialog dlg(this->rows, this->cols, this->mines, this);
	if (dlg.exec() == QDialog::Accepted)
	{
		resetGame(dlg.getRows(), dlg.getCols(), dlg.getMines());
	}
}

QDataStream &operator<<(QDataStream &out, const Cell &cell)
{
	out << cell.mine_ << cell.reveal_ << cell.hasFlag_ << cell.mineCount_;
	return out;
}

QDataStream &operator>>(QDataStream &in, Cell &cell)
{
	in >> cell.mine_ >> cell.reveal_ >> cell.hasFlag_ >> cell.mineCount_;
	cell.button = nullptr;
	return in;
}

QDataStream &operator<<(QDataStream &out, const GameState &state)
{
	out << state.rows << state.cols << state.mines << state.timeElapsed << state.flagsPlaced << state.gameActive
		<< state.firstClick << state.boardData;
	return out;
}

QDataStream &operator>>(QDataStream &in, GameState &state)
{
	in >> state.rows >> state.cols >> state.mines >> state.timeElapsed >> state.flagsPlaced >> state.gameActive >>
		state.firstClick >> state.boardData;
	return in;
}

QString MineSweeperWindow::getAutoSaveFilePath() const
{
	return QCoreApplication::applicationDirPath() + QDir::separator() + autoSaveFileName;
}

QString MineSweeperWindow::getQuickSaveFilePath() const
{
	return QCoreApplication::applicationDirPath() + QDir::separator() + quickSaveFileName;
}

void MineSweeperWindow::saveAutoSave()
{
	if (!gameActive && timeElapsed == 0 && firstClick)
	{
		QFile::remove(getAutoSaveFilePath());
		qDebug() << "AutoSave: No active game to save. Old autosave (if any) removed.";
		return;
	}
	QFile file(getAutoSaveFilePath());
	if (!file.open(QIODevice::WriteOnly))
	{
		qWarning() << "AutoSave: Could not open autosave file for writing:" << file.errorString();
		return;
	}
	QDataStream out(&file);
	out.setVersion(QDataStream::Qt_5_4);
	out << getCurrentGameState();
	file.close();
	qDebug() << "AutoSave: Game auto-saved to" << getAutoSaveFilePath();
}

bool MineSweeperWindow::tryLoadAutoSaveOnStartup()
{
	QString filePath = getAutoSaveFilePath();
	QFile file(filePath);
	if (!file.exists())
	{
		qDebug() << "AutoSave: No autosave file found at startup:" << filePath;
		return false;
	}
	if (!file.open(QIODevice::ReadOnly))
	{
		qWarning() << "AutoSave: Cannot open autosave file at startup:" << file.errorString();
		return false;
	}

	QDataStream in(&file);
	in.setVersion(QDataStream::Qt_5_4);
	GameState loadedState;
	in >> loadedState;
	file.close();

	if (in.status() != QDataStream::Ok)
	{
		qWarning() << "AutoSave: Error reading autosave file. Deleting it.";
		QFile::remove(filePath);
		return false;
	}
	if (loadedState.rows <= 0 || loadedState.cols <= 0 || loadedState.boardData.isEmpty() ||
		loadedState.boardData.size() != loadedState.rows || loadedState.boardData[0].size() != loadedState.cols)
	{
		qWarning() << "AutoSave: Autosave file corrupted or invalid format. Deleting it.";
		QFile::remove(filePath);
		return false;
	}

	if (!loadedState.gameActive && !loadedState.firstClick)
	{
		qDebug() << "AutoSave: Autosaved game was already completed. Not loading. Deleting autosave.";
		QFile::remove(filePath);
		return false;
	}

	restoreGameState(loadedState);
	qDebug() << "AutoSave: Game loaded from autosave.";
	return true;
}

void MineSweeperWindow::closeEvent(QCloseEvent *event)
{
	if (gameActive && !firstClick)
	{
		saveAutoSave();
	}
	else
	{
		QFile::remove(getAutoSaveFilePath());
		qDebug() << "AutoSave: removing old autosave.";
	}
	QMainWindow::closeEvent(event);
}
