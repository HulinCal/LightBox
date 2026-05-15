#ifndef APPLICATION_H
#define APPLICATION_H

#include <QKeyEvent>
#include <QApplication>

class Application : public QApplication
{
    Q_OBJECT
   public:
     Application(int &argc, char **argv, int flag = ApplicationFlags);
     virtual ~Application();

   protected:
     bool notify(QObject *obj, QEvent *event) Q_DECL_OVERRIDE;

   signals:
     void sig_handle(bool);
};

#endif // APPLICATION_H
