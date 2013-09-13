#include "eCommander.h"
#include <QtGui/QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    eCommander w;
    w.show();
    return a.exec();
}
