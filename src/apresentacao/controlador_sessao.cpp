/**
 * @file controlador_sessao.cpp
 * @brief Implementacao de ControladorSessao
 */
#include "controlador_sessao.h"

ControladorSessao::ControladorSessao(Fabrica& fabrica, Banco& banco, QObject* parent)
    : QObject(parent), fabrica_(fabrica), banco_(banco) {}

ControladorSessao::~ControladorSessao() {
    // os servicos guardam referencia para a sessao: apagam primeiro
    estoque_.reset();
    cadastros_.reset();
    sessao_.reset();
}

int ControladorSessao::quantidadeUsuarios() const { return banco_.quantidadeUsuarios(); }

const Usuario& ControladorSessao::usuario(int i) const { return banco_.usuario(i); }

bool ControladorSessao::operarComo(int idUsuario) {
    const Usuario* u = banco_.buscarUsuario(idUsuario);
    if (!u) return false;
    estoque_.reset();
    cadastros_.reset();
    sessao_.reset(fabrica_.criarSessao(*u));
    cadastros_.reset(fabrica_.criarServicoCadastros(*sessao_, banco_));
    estoque_.reset(fabrica_.criarServicoEstoque(*sessao_, banco_));
    emit sessaoAlterada();
    return true;
}

bool ControladorSessao::temSessao() const { return sessao_ != nullptr; }

const Usuario& ControladorSessao::usuarioAtual() const { return sessao_->usuario(); }

ServicoCadastros& ControladorSessao::cadastros() { return *cadastros_; }

ServicoEstoque& ControladorSessao::estoque() { return *estoque_; }
