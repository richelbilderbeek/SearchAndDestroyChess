#include <QApplication>

#include "qtchesswindow.h"

int main(int argc, char * argv[])
{
  QApplication application(argc, argv);
  QtChessWindow window;
#ifdef Q_OS_WASM
  // In the browser, the game fills the web page, without a window frame
  window.setWindowFlags(Qt::FramelessWindowHint);
  window.showMaximized();
#else
  window.show();
#endif
  return application.exec();
}
