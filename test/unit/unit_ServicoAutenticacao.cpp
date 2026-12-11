/**
 * @file unit_ServicoAutenticacao.cpp
 * @brief Testes unitarios de ServicoAutenticacaoImpl
 */
#include <cassert>
#include "unit_ServicoAutenticacao.h"
#include "servico_autenticacao_impl.h"
#include "banco_impl.h"

namespace {
void cadastrar(BancoImpl& banco) {
    DadosUsuario d = {31, "Pedro Alves", Perfil::OperadorCaixa, 1, "pedro"};
    banco.adicionarUsuario(d, ServicoAutenticacaoImpl::calcularHash("pedro", "1234"));
}
}

void unit_ServicoAutenticacao_hash(void){
    std::string h = ServicoAutenticacaoImpl::calcularHash("pedro", "1234");
    assert(h.size() == 16);
    assert(h == ServicoAutenticacaoImpl::calcularHash("pedro", "1234"));
    assert(h != ServicoAutenticacaoImpl::calcularHash("pedro", "1235"));
    assert(h != ServicoAutenticacaoImpl::calcularHash("joana", "1234"));   // login e o sal
    assert(h != "1234");                                                   // nao guarda a senha
}

void unit_ServicoAutenticacao_entrar(void){
    BancoImpl banco;
    cadastrar(banco);
    ServicoAutenticacaoImpl auth(banco);
    Resultado<std::shared_ptr<Sessao> > r = auth.entrar("pedro", "1234");
    assert(r.ok() && r.valor);
    assert(r.valor->usuario().id() == 31 && r.valor->usuario().perfil() == Perfil::OperadorCaixa);
}

void unit_ServicoAutenticacao_recusas(void){
    BancoImpl banco;
    cadastrar(banco);
    ServicoAutenticacaoImpl auth(banco);
    assert(auth.entrar("", "1234").erro == Erro::CampoVazio);
    assert(auth.entrar("pedro", "").erro == Erro::CampoVazio);
    Resultado<std::shared_ptr<Sessao> > errada = auth.entrar("pedro", "9999");
    Resultado<std::shared_ptr<Sessao> > naoExiste = auth.entrar("joao", "1234");
    assert(errada.erro == Erro::CredenciaisInvalidas && !errada.valor);
    assert(naoExiste.erro == Erro::CredenciaisInvalidas);
    assert(errada.mensagem == naoExiste.mensagem);   // nao revela se o login existe
    ServicoAutenticacaoImpl semBanco;
    assert(semBanco.entrar("pedro", "1234").erro == Erro::CredenciaisInvalidas);
}

void run_unit_tests_ServicoAutenticacao(void){
    unit_ServicoAutenticacao_hash();
    unit_ServicoAutenticacao_entrar();
    unit_ServicoAutenticacao_recusas();
}
