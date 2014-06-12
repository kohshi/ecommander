#include "CommandLooper.h"

#include <QString>
#include <QFileInfo>
#include <QApplication>
#include <QProcess>
#include <QStringList>
#include <QProcessEnvironment>

#include <QDebug>

CommandLooper::CommandLooper(QObject *parent){
    mpProc = new QProcess(this);
    mpProc->setProcessChannelMode(QProcess::MergedChannels);

    connect(mpProc, SIGNAL(finished(int, QProcess::ExitStatus)), this, SLOT(processDone(int, QProcess::ExitStatus)));
    connect(mpProc, SIGNAL(readyReadStandardOutput()), this, SLOT(processOutput()));
    //connect(mpProc, SIGNAL(readyReadStandardError()), this, SLOT(processOutput()));

    mWasCanceled = false;
    mFileList.clear();
}

CommandLooper::~CommandLooper(){
    if (mpProc->state() == QProcess::Running) {
        mpProc->kill();
        mpProc->waitForFinished();
    }
    delete mpProc;
}

void CommandLooper::run(){
    foreach(QString ifname, mFileList){

        QFileInfo finfo(ifname);
        QString ofname;
        ofname = (mOutputDir.isEmpty() ? finfo.absolutePath() : mOutputDir) + "/" + finfo.baseName() + ".mp4";
        QString cmd = "/usr/local/bin/ffmpeg";
        QString cmd = QApplication::applicationDirPath() + "/bin/ffmpeg";
        QStringList args = QStringList() << "-y" << "-i" << ifname
                        << "-vcodec" << "copy" << "-acodec" << "libfaac" << "-ab" << "128k" << ofname;
        qDebug() << args;

        QString dylibPath = QApplication::applicationDirPath() + "/bin";
        QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
        env.insert("DYLD_LIBRARY_PATH", dylibPath);
        mpProc->setProcessEnvironment(env);
        mpProc->setWorkingDirectory(QApplication::applicationDirPath());
        mpProc->start(cmd, args);
        mpProc->waitForFinished(-1);
        qDebug() << "done " << finfo.fileName();
        emit done(mFileList.indexOf(ifname));

        if(mWasCanceled){
            mWasCanceled = false;
            break;
        }
    }
    emit finished();
    mWasCanceled = false;
}

void CommandLooper::stop(){
    mWasCanceled = true;
    if (mpProc->state() == QProcess::Running) {
        mpProc->kill();
    }
}

void CommandLooper::addFile(QString file){
    mFileList.push_back(file);
}

void CommandLooper::removeFile(QString file){
    mFileList.removeAll(file);
}

void CommandLooper::clear(){
    mFileList.clear();
}

void CommandLooper::setOutputDir(QString dir){
    mOutputDir = dir;
}

void CommandLooper::processDone(int exitCode, QProcess::ExitStatus exitStatus){
    qDebug() << "exitCode " << exitCode << "stat " << exitStatus;
}

void CommandLooper::processOutput(){
    QByteArray data = mpProc->readAll();
    if(data.size() > 0){
        emit output(data);
    }
}
