/**
 * @file main.cpp
 * @brief Ponto de montagem (composition root) do Bom-Preco
 * @details Unico lugar que junta as tres camadas: escolhe a familia da
 *          Abstract Factory (FabricaSQLite), cria o Banco (acessoDados), injeta
 *          o Banco nos servicos (logicaNegocio) e os servicos nas telas
 *          (apresentacao). Nenhuma camada cria objetos das outras.
 */
#include <memory>
#include <QApplication>
#include <QDir>
#include <QMessageBox>
#include "fabrica_sqlite.h"
#include "dados_iniciais.h"
#include "janela_principal.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    const std::string arquivo =
        QDir(QCoreApplication::applicationDirPath()).filePath("bompreco.db").toStdString();

    try {
        // a ordem das declaracoes garante que cada objeto e destruido antes
        // daqueles de que ele depende (servicos -> sessao -> banco -> fabrica)
        std::unique_ptr<Fabrica> fabrica(new FabricaSQLite(arquivo));
        std::unique_ptr<Banco> banco(fabrica->criarBanco());
        popularDadosIniciais(*fabrica, *banco);

        // provisorio ate a tela de login (Fase 3): entra como a gerente da unidade 1
        std::unique_ptr<ServicoAutenticacao> autenticacao(fabrica->criarServicoAutenticacao(*banco));
        Resultado<std::shared_ptr<Sessao> > sessao = autenticacao->entrar("fernanda", "1234");
        if (!sessao.ok())
            throw ErroPersistencia(sessao.mensagem);
        std::unique_ptr<ServicoEstoque> estoque(fabrica->criarServicoEstoque(*sessao.valor, *banco));

        JanelaPrincipal janela(*estoque);   // injecao do servico na apresentacao
        janela.show();
        return app.exec();
    } catch (const ErroPersistencia& e) {
        QMessageBox::critical(nullptr, "Bom-Preco",
                              QString("Erro no banco de dados:\n%1").arg(e.what()));
        return 1;
    }
}
