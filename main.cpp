#include "PointCloudViewer.h"
#include <QtWidgets/QApplication>
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    PointCloudViewer window;
    window.show();
    return app.exec();
}
