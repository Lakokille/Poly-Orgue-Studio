#include <QApplication>
#include <polyorguestudio.h>
#include <QIcon>

int main(int argc, char** argv)
{
    QApplication App(argc,argv);

    //Logo de l'application
    App.setWindowIcon(QIcon(":/PolyOrgueLogo.png"));

    PolyOrgueStudio W1;

    W1.show();

    return App.exec();
}
