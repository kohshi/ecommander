#ifndef ECOMMANDER_H
#define ECOMMANDER_H

#include <QtGui/QMainWindow>
#include "ui_eCommander.h"

#include <QStringList>
#include <QProcess>

class QStringListModel;
class QProcess;
class QProgressDialog;

class CommandLooper;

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

    CommandLooper *mpLooper;
    QThread       *mpLooperThread;
    
    QProgressDialog *mpProgressDialog;
    
private slots:
    void onClear();
    void onDelete();
    void onExecute();
    void onCanceled();
    
    void updateProgress(int index);
    void finishProgress();
    void printOutput(QByteArray data);
};

#endif // ECOMMANDER_H
