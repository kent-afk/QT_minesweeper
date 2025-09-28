#include "includes.h"
class SettingsDialog : public QDialog
{
	Q_OBJECT

  public:
	explicit SettingsDialog(int currentRows, int currentCols, int currentMines, QWidget *parent = nullptr);
	~SettingsDialog();

	int getRows() const;
	int getCols() const;
	int getMines() const;

  private:
	QSpinBox *rowsSpinBox;
	QSpinBox *colsSpinBox;
	QSpinBox *minesSpinBox;
};
