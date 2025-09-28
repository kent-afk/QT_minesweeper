#include "mainwindow.h"

QCoreApplication *createApplication(int &argc, char *argv[], bool &isDebug)
{
	isDebug = false;
	for (int i = 1; i < argc; ++i)
	{
		if (!strcmp(argv[i], "-dbg"))
		{
			qDebug() << "dbg mode";
			isDebug = true;
			break;
		}
	}
	qDebug() << "Debug feature enabled:" << isDebug;
	return new QApplication(argc, argv);
}

int main(int argc, char *argv[])
{
	bool debugFeatureEnabled = false;
	QScopedPointer< QCoreApplication > app(createApplication(argc, argv, debugFeatureEnabled));

	if (qobject_cast< QApplication * >(app.data()))
	{
		qDebug() << "Запуск Сапёра...";
		MineSweeperWindow w(debugFeatureEnabled);
		w.show();
		return app->exec();
	}
	else
	{
		qDebug() << ".";

		return app->exec();
	}
}
