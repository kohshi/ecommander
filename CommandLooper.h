#ifndef COMMANDLOOPER_H
#define COMMANDLOOPER_H

#include <QObject>
#include <QStringList>
#include <QProcess>

class CommandLooper : public QObject{
    Q_OBJECT;
public:
    CommandLooper(QObject *parent = 0);
    ~CommandLooper();

    void addFile(QString file);
    void removeFile(QString file);
    const QStringList &fileList()const;
    void clear();
    void setOutputDir(QString dir);

signals:
    void done(int index);
    void finished();
    void output(QByteArray data);
    
public slots:
    void run();
    void stop();

private:
    QStringList      mFileList;
    QString          mOutputDir;
    QProcess         *mpProc;

    volatile bool    mWasCanceled;

private slots:
    void processDone(int exitCode, QProcess::ExitStatus exitStatus);
    void processOutput();
};


inline const QStringList &CommandLooper::fileList()const{ return mFileList; }

#endif//COMMANDLOOPER_H
