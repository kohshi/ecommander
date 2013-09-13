#ifndef ECOMMANDER_H
#define ECOMMANDER_H

#include <QtGui/QMainWindow>
#include "ui_eCommander.h"

#include <QStringList>
#include <QProcess>

class QStringListModel;
class QProcess;

class eCommander : public QMainWindow
{
    Q_OBJECT

public:
    eCommander(QWidget *parent = 0, Qt::WFlags flags = 0);
    ~eCommander();
    void dragEnterEvent(QDragEnterEvent *e);
    void dropEvent(QDropEvent *e);

private:
    Ui::eCommanderClass ui;
    
    QStringListModel *mpFileListModel;
    QStringList      mFileList;
    QProcess         *mpProc;
    
private slots:
    void onClear(bool);
    void onExecute(bool);

    void processDone(int exitCode, QProcess::ExitStatus exitStatus);
};

#endif // ECOMMANDER_H
