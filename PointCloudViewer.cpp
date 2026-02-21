#include "PointCloudViewer.h"
#include "ui_PointCloudViewer.h"
PointCloudViewer::PointCloudViewer(QWidget *parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);
    initPCV();
}

PointCloudViewer::~PointCloudViewer()
{
    if (settings) {
        delete settings;
        settings = nullptr;
    }
}

void PointCloudViewer::initPCV() {
    //设置窗口名称
    QString str = "PointCloudViewer";
    this->setWindowTitle(str);

    showLogItem(QStringLiteral("PCV 系统"), QStringLiteral("系统正在初始化..."));

    logStr = QStringLiteral("主窗口位置已还原: ") + QStringLiteral("X-Y-Width-Height(%1,%2,%3,%4)")
        .arg(this->x())
        .arg(this->y())
        .arg(this->width())
        .arg(this->height());
    showLogItem(QStringLiteral("PCV 窗口"), logStr);

    //写ini文件，记录当前窗口位置和大小：
    QString wstrFilePath = qApp->applicationDirPath() + "/setting.ini"; // .ini放在工程源文件目录下
    settings = new QSettings(wstrFilePath, QSettings::IniFormat); //用QSetting获取ini文件中的数据
    // settings->clear();                     //清空当前配置文件中的内容
}

void PointCloudViewer::showLogItem(QString item, QString info) {

    logStr = "[" + QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss") +
        "] " + " [ " + item + " ] " + info;
    logList.push_back(logStr);
    ui.logList->addItem(logStr);

}