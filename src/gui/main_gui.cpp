#include "janela_principal.hpp"
#include <QApplication>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    JanelaPrincipal janela;
    janela.show();

    return app.exec();
}
