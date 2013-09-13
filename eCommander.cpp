#include "eCommander.h"

#include <QStringListModel>
#include <QDragEnterEvent>
#include <QUrl>
#include <QFileInfo>
#include <QProcess>
#include <QDebug>

eCommander::eCommander(QWidget *parent, Qt::WFlags flags)
    : QMainWindow(parent, flags)
{
    ui.setupUi(this);

    mpProc = new QProcess(this);
    connect(mpProc, SIGNAL(finished(int, QProcess::ExitStatus)), this, SLOT(processDone(int, QProcess::ExitStatus)));

    connect(ui.buttonExecute, SIGNAL(clicked(bool)), this, SLOT(onExecute(bool)));
    connect(ui.buttonClear, SIGNAL(clicked(bool)), this, SLOT(onClear(bool)));

    setAcceptDrops(true);
    
    mpFileListModel = new QStringListModel(this);
    mFileList.clear();
    mpFileListModel->setStringList(mFileList);
    ui.fileListView->setModel(mpFileListModel);

}

eCommander::~eCommander()
{
    if (mpProc->state() == QProcess::Running) {
        mpProc->kill();
        mpProc->waitForFinished();
    }
    delete mpProc;
}


void eCommander::dragEnterEvent(QDragEnterEvent *e){
    if(e->mimeData()->hasFormat("text/uri-list")){
        e->acceptProposedAction();
    }
}

void eCommander::dropEvent(QDropEvent *e){

    if(e->mimeData()->hasUrls()){
        foreach(QUrl url, e->mimeData()->urls()){
            mFileList.push_back(url.toLocalFile());
        }
    }
    mpFileListModel->setStringList(mFileList);
}

void eCommander::onClear(bool clicked){
    qDebug("onClear");
    mFileList.clear();
    mpFileListModel->setStringList(mFileList);
}

void eCommander::onExecute(bool checked){
    qDebug("onExecute");
    foreach(QString ifname, mFileList){

        QFileInfo finfo(ifname);
        QString ofname;
        ofname = finfo.absolutePath() + "/" + finfo.baseName() + ".mov";
        QString cmd = "./bin/ffmpeg -y -i " + ifname + " -vcodec copy -acodec libfaac -ab 128k " + ofname;
        qDebug() << cmd;

        mpProc->setWorkingDirectory(QApplication::applicationDirPath());
        mpProc->start(cmd);
    }
}



void eCommander::processDone(int exitCode, QProcess::ExitStatus exitStatus){
    qDebug() << "exitCode " << exitCode << "stat " << exitStatus;
}

