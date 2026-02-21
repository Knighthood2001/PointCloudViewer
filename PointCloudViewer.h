#pragma once

#include <QtWidgets/QMainWindow>
#include <QSettings>
#include <QDateTime>
#include <QFileDialog>
#include <QDir>

#include <vtkGenericOpenGLRenderWindow.h>
#include <vtkRenderWindow.h>
#include <QVTKRenderWidget.h>
#include <QVTKOpenGLNativeWidget.h>

#include <pcl/visualization/pcl_visualizer.h>
#include <pcl/io/pcd_io.h>
#include <pcl/io/ply_io.h>
#include <pcl/filters/filter.h>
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
    void initialVtkWidget();
    Ui::PointCloudViewer ui;
private:
    QString logStr;  // 日志内容string
    QSettings* settings;
    QStringList logList;  // 日志列表


public slots:
    //连接信号槽
    void connectSS();
    void loadPCDFile();

protected:
    //创建一个共享的PCLVisualizer 对象用于显示
    boost::shared_ptr<pcl::visualization::PCLVisualizer> viewer_;
};

