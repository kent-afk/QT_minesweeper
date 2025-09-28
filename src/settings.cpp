#include "settings.h"

SettingsDialog::SettingsDialog(int currentRows, int currentCols, int currentMines, QWidget *parent) : QDialog(parent)
{
	setWindowTitle("Настройки новой игры");

	QFormLayout *formLayout = new QFormLayout;

	rowsSpinBox = new QSpinBox(this);
	rowsSpinBox->setRange(5, 30);
	rowsSpinBox->setValue(currentRows);
	formLayout->addRow("Строк: ", rowsSpinBox);

	colsSpinBox = new QSpinBox(this);
	colsSpinBox->setRange(5, 50);
	colsSpinBox->setValue(currentCols);
	formLayout->addRow("Столбцов: ", colsSpinBox);

	minesSpinBox = new QSpinBox(this);
	minesSpinBox->setRange(1, 200);
	minesSpinBox->setValue(currentMines);
	formLayout->addRow("Мин: ", minesSpinBox);

	QPushButton *okButton = new QPushButton("OK", this);
	QPushButton *cancelButton = new QPushButton("Отмена", this);

	connect(okButton, &QPushButton::clicked, this, &SettingsDialog::accept);
	connect(cancelButton, &QPushButton::clicked, this, &SettingsDialog::reject);

	QHBoxLayout *buttonLayout = new QHBoxLayout;
	buttonLayout->addStretch();
	buttonLayout->addWidget(okButton);
	buttonLayout->addWidget(cancelButton);

	QVBoxLayout *mainLayoutDialog = new QVBoxLayout(this);
	mainLayoutDialog->addLayout(formLayout);
	mainLayoutDialog->addLayout(buttonLayout);

	setLayout(mainLayoutDialog);

	auto updateMaxMines = [this]()
	{
		int maxPossibleMines = rowsSpinBox->value() * colsSpinBox->value() - 9;
		if (maxPossibleMines < 1)
			maxPossibleMines = 1;
		minesSpinBox->setMaximum(maxPossibleMines);
	};
	connect(rowsSpinBox, QOverload< int >::of(&QSpinBox::valueChanged), this, updateMaxMines);
	connect(colsSpinBox, QOverload< int >::of(&QSpinBox::valueChanged), this, updateMaxMines);
	updateMaxMines();
}

SettingsDialog::~SettingsDialog() {}

int SettingsDialog::getRows() const
{
	return rowsSpinBox->value();
}

int SettingsDialog::getCols() const
{
	return colsSpinBox->value();
}

int SettingsDialog::getMines() const
{
	return minesSpinBox->value();
}
