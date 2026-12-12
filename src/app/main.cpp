/**
 * @file main.cpp
 * @brief Executavel do Bom-Preco (bompreco.exe)
 * @details So monta as pecas, e so conhece INTERFACES: pede a aplicacao.dll
 *          a fabrica da familia SQLite (novaFabricaSQLite), cria o Banco pela
 *          fabrica e injeta a Fabrica e o Banco na janela criada pela
 *          apresentacao.dll (novaJanelaPrincipal). Nenhum cabecalho de classe
 *          concreta e incluido aqui, entao o executavel roda com qualquer
 *          versao das DLLs que respeite as interfaces.
 */
#include <memory>
#include <QApplication>
#include <QDir>
#include <QMainWindow>
#include <QMessageBox>
#include "aplicacao.h"
#include "interface_grafica.h"

/**
 * @brief Monta a aplicacao e abre a janela principal
 * @param argc numero de argumentos (repassado ao Qt)
 * @param argv argumentos (repassados ao Qt)
 * @return codigo de saida do laco de eventos (1 se o banco nao abrir)
 */
int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    // o banco fica ao lado do executavel
    const std::string arquivo =
        QDir(QCoreApplication::applicationDirPath()).filePath("bompreco.db").toStdString();

    try {
        // a ordem das declaracoes garante que cada objeto e destruido antes
        // daqueles de que ele depende (janela -> banco -> fabrica)
        std::unique_ptr<Fabrica> fabrica(novaFabricaSQLite(arquivo));
        std::unique_ptr<Banco> banco(fabrica->criarBanco());
        popularDadosIniciais(*fabrica, *banco);

        std::unique_ptr<QMainWindow> janela(novaJanelaPrincipal(*fabrica, *banco));
        janela->show();
        return app.exec();
    } catch (const ErroPersistencia& e) {
        QMessageBox::critical(nullptr, "Bom-Preço",
                              QString("Erro no banco de dados:\n%1").arg(e.what()));
        return 1;
    }
}
