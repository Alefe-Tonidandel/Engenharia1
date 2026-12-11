/**
 * @file main.cpp
 * @brief Ponto de montagem (composition root) do Bom-Preco
 * @details Unico lugar que junta as tres camadas: escolhe a familia da
 *          Abstract Factory (FabricaSQLite), cria o Banco (acessoDados) e injeta
 *          a Fabrica e o Banco, pelas interfaces da logica, no controlador da
 *          apresentacao, que cria os servicos do usuario em operacao.
 *          Nenhuma camada cria objetos das outras.
 */
#include <memory>
#include <QApplication>
#include <QDir>
#include <QMessageBox>
#include "fabrica_sqlite.h"
#include "dados_iniciais.h"
#include "controlador_sessao.h"
#include "janela_principal.h"

/**
 * @brief Monta a aplicacao e abre a janela principal
 * @param argc numero de argumentos (repassado ao Qt)
 * @param argv argumentos (repassados ao Qt)
 * @return codigo de saida do laco de eventos (1 se o banco nao abrir)
 */
int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    const std::string arquivo =
        QDir(QCoreApplication::applicationDirPath()).filePath("bompreco.db").toStdString();

    try {
        // a ordem das declaracoes garante que cada objeto e destruido antes
        // daqueles de que ele depende (janela -> controlador -> banco -> fabrica)
        std::unique_ptr<Fabrica> fabrica(new FabricaSQLite(arquivo));
        std::unique_ptr<Banco> banco(fabrica->criarBanco());
        popularDadosIniciais(*fabrica, *banco);

        ControladorSessao controlador(*fabrica, *banco);   // injecao na apresentacao
        JanelaPrincipal janela(controlador);
        janela.show();
        return app.exec();
    } catch (const ErroPersistencia& e) {
        QMessageBox::critical(nullptr, "Bom-Preço",
                              QString("Erro no banco de dados:\n%1").arg(e.what()));
        return 1;
    }
}
