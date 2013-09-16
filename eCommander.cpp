#include "eCommander.h"
#include "CommandLooper.h"

#include <QStringListModel>
#include <QDragEnterEvent>
#include <QUrl>
#include <QFileInfo>
#include <QProcess>
#include <QThread>
#include <QProgressDialog>
#include <QFileInfo>
#include <QDirIterator>
#include <QStringList>

#include <QDebug>

eCommander::eCommander(QWidget *parent, Qt::WFlags flags)
    : QMainWindow(parent, flags)
{
    ui.setupUi(this);

    mpLooper = new CommandLooper(this);
    mpProgressDialog = new QProgressDialog(this);

    connect(ui.buttonExecute, SIGNAL(clicked(bool)), this, SLOT(onExecute(bool)));
    connect(ui.buttonClear, SIGNAL(clicked(bool)), this, SLOT(onClear(bool)));

    connect(mpLooper, SIGNAL(done(int)), this, SLOT(updateProgress(int)));
    connect(mpLooper, SIGNAL(finished()), this, SLOT(finishProgress()));
    connect(mpLooper, SIGNAL(output(QByteArray)), this, SLOT(printOutput(QByteArray)));

    QList<QPushButton *> L = mpProgressDialog->findChildren<QPushButton *>();
    QPushButton *cancel = L[0];
    connect(cancel, SIGNAL(clicked(bool)), this, SLOT(onCanceled(bool)));

    setAcceptDrops(true);
    
    mpFileListModel = new QStringListModel(this);
    mpFileListModel->setStringList(mpLooper->fileList());
    ui.fileListView->setModel(mpFileListModel);

    mpLooperThread = new QThread();
    mpLooper->moveToThread(mpLooperThread);
}

eCommander::~eCommander()
{
    mpLooper->stop();
    mpLooperThread->quit();
    mpLooperThread->wait();
}

void eCommander::dragEnterEvent(QDragEnterEvent *e){
    if(e->mimeData()->hasFormat("text/uri-list")){
        e->acceptProposedAction();
    }
}

void eCommander::dropEvent(QDropEvent *e){
    if(e->mimeData()->hasUrls()){
        foreach(QUrl url, e->mimeData()->urls()){
            QFileInfo fileInfo(url.path());
            if(fileInfo.isFile()){
                mpLooper->addFile(url.toLocalFile());
            }
            else if(fileInfo.isDir()){
                QStringList targetExts;
                targetExts << "mts" << "m2ts";

                QDirIterator dirWalker(fileInfo.absoluteFilePath(), QDir::Files | QDir::NoSymLinks, QDirIterator::Subdirectories);
                while(dirWalker.hasNext()){
                    dirWalker.next();// take next
                    QFileInfo curFileInfo = dirWalker.fileInfo();

                    if(curFileInfo.isFile() && targetExts.contains(curFileInfo.completeSuffix(), Qt::CaseInsensitive)){
                        mpLooper->addFile(curFileInfo.filePath());
                    }
                }
            }
        }

        e->acceptProposedAction();
    }
    mpFileListModel->setStringList(mpLooper->fileList());
}

void eCommander::onClear(bool clicked){
    qDebug("onClear");
    mpLooper->clear();
    mpFileListModel->setStringList(mpLooper->fileList());
    ui.commandOutput->clear();
}

void eCommander::onExecute(bool checked){
    qDebug("onExecute");

    ui.commandOutput->clear();

    mpProgressDialog->setMinimum(0);
    mpProgressDialog->setMaximum(mpLooper->fileList().size());
    mpProgressDialog->setValue(0);
    mpProgressDialog->show();

    mpLooperThread->start();
    QMetaObject::invokeMethod(mpLooper, "run");
}

void eCommander::onCanceled(bool checked){
    qDebug() << "onCanceled";
    mpLooper->stop();
}

void eCommander::updateProgress(int index){
    qDebug() << "updateProgress" << index;
    mpProgressDialog->setValue(index+1);
}

void eCommander::finishProgress(){
    qDebug() << "finishProgress";
    mpProgressDialog->hide();
}

void eCommander::printOutput(QByteArray data){
    QString msg = QString(data.data());
    ui.commandOutput->append(msg);
}
