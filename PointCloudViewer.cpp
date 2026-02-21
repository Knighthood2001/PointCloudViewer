#include "PointCloudViewer.h"
#include "ui_PointCloudViewer.h"
PointCloudViewer::PointCloudViewer(QWidget *parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);
    initPCV();
    initialVtkWidget();
    connectSS();

    showLogItem(QStringLiteral("PCV 系统"), QStringLiteral("系统初始化完成。"));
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

// 先定义点云类型（根据你的实际需求，这里用最基础的PointXYZ）
using PointCloudT = pcl::PointCloud<pcl::PointXYZ>;
using PointCloudTPtr = PointCloudT::Ptr;

void PointCloudViewer::loadPCDFile()
{
    // 1. 弹出文件选择对话框，仅支持PCD/PLY格式
    QString filePathWithName = QFileDialog::getOpenFileName(
        this,
        tr("Open point cloud"),
        QDir::homePath(), // 默认打开用户主目录（替代旧的lastPath）
        tr("Point cloud data (*.pcd *.ply)")
    );

    // 2. 判空：用户取消选择则直接返回
    if (filePathWithName.isEmpty()) {
        return;
    }

    // 3. 初始化点云对象
    pcl::PointCloud<pcl::PointXYZ>::Ptr cloud_tmp(new pcl::PointCloud<pcl::PointXYZ>);
    int return_status = -1;
    std::string file_path = filePathWithName.toStdString();

    // 4. 判断文件后缀，加载对应格式的点云
    if (filePathWithName.endsWith(".pcd", Qt::CaseInsensitive)) {
        return_status = pcl::io::loadPCDFile(file_path, *cloud_tmp);
    }
    else if (filePathWithName.endsWith(".ply", Qt::CaseInsensitive)) {
        return_status = pcl::io::loadPLYFile(file_path, *cloud_tmp);
    }
    else {
        // 非PCD/PLY格式，直接返回
        return;
    }

    // 5. 检查点云加载是否成功
    if (return_status != 0 || cloud_tmp->empty()) {
        return; // 加载失败/点云为空，直接返回
    }
    // 7. VTK渲染核心逻辑：移除旧点云→添加新点云→刷新
    viewer_->removeAllPointClouds(); // 清空旧点云，避免重叠
    viewer_->addPointCloud(cloud_tmp, "cloud"); // 添加新点云（标识"cloud"）
    viewer_->setPointCloudRenderingProperties(pcl::visualization::PCL_VISUALIZER_POINT_SIZE, 5); // 设置点大小
    viewer_->resetCamera(); // 自动调整视角，让点云居中显示

    // 8. 刷新VTK组件，确保点云显示
    ui.qvtkWidget->renderWindow()->Render();
}

//连接信号槽
void PointCloudViewer::connectSS()
{
    connect(ui.actionload_point_cloud,
        &QAction::triggered,
        this,
        &PointCloudViewer::loadPCDFile);

}

void PointCloudViewer::initialVtkWidget() {
    vtkSmartPointer<vtkRenderer> renderer = vtkSmartPointer<vtkRenderer>::New();
    vtkSmartPointer<vtkGenericOpenGLRenderWindow> renderWindow =
        vtkSmartPointer<vtkGenericOpenGLRenderWindow>::New();
    renderWindow->AddRenderer(renderer);
    viewer_.reset(new pcl::visualization::PCLVisualizer(renderer, renderWindow,
        "viewer", false));
    // 参数为 R, G, B (取值范围 0.0 ~ 1.0)，浅灰色
    viewer_->setBackgroundColor(0, 0, 0.196);
    // 如果需要设置渐变背景（上半部分+下半部分），可以用：
    // view->setBackgroundColor(0.1, 0.1, 0.1, 0.2, 0.2, 0.2);
    viewer_->setupInteractor(ui.qvtkWidget->interactor(),
        ui.qvtkWidget->renderWindow());
    ui.qvtkWidget->setRenderWindow(viewer_->getRenderWindow());
}