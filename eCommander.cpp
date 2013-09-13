#include "eCommander.h"
#include "CommandLooper.h"

#include <QStringListModel>
#include <QDragEnterEvent>
#include <QUrl>
#include <QFileInfo>
#include <QProcess>
#include <QThread>

#include <QDebug>

eCommander::eCommander(QWidget *parent, Qt::WFlags flags)
    : QMainWindow(parent, flags)
{
    ui.setupUi(this);

    mpLooper = new CommandLooper(this);

    connect(ui.buttonExecute, SIGNAL(clicked(bool)), this, SLOT(onExecute(bool)));
    connect(ui.buttonClear, SIGNAL(clicked(bool)), this, SLOT(onClear(bool)));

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
            mpLooper->addFile(url.toLocalFile());
        }
    }
    mpFileListModel->setStringList(mpLooper->fileList());
}

void eCommander::onClear(bool clicked){
    qDebug("onClear");
    mpLooper->clear();
    mpFileListModel->setStringList(mpLooper->fileList());
}

void eCommander::onExecute(bool checked){
    qDebug("onExecute");
    mpLooperThread->start();
    QMetaObject::invokeMethod(mpLooper, "run");
}



