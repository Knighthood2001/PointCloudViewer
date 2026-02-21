#pragma once

#include <QtWidgets/QMainWindow>
#include <QSettings>
#include <QDateTime>
#include "ui_PointCloudViewer.h"
class FileMenu;
class PointCloudViewer : public QMainWindow
{
    Q_OBJECT

public:
    PointCloudViewer(QWidget *parent = nullptr);
    ~PointCloudViewer();
    void initPCV();
    void showLogItem(QString item, QString info);

    Ui::PointCloudViewer ui;
private:
    QString logStr;  // 日志内容string
    QSettings* settings;
    QStringList logList;  // 日志列表

};

