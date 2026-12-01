/**
 * @file fabrica_impl.h
 * @brief Declaracao de FabricaImpl
 */
#ifndef FABRICA_MEMORIA_H
#define FABRICA_MEMORIA_H

#include "fabrica.h"

class FabricaImpl : public Fabrica{
public:
    FabricaImpl();
    FabricaImpl(const FabricaImpl& o);
    FabricaImpl& operator=(const FabricaImpl& o);
    ~FabricaImpl();

    Banco* criarBanco() override;
    Usuario* criarUsuario(int id, const std::string& nome, Perfil perfil, int idUnidade) override;
    Sessao* criarSessao(const Usuario& u) override;
    ServicoCadastros* criarServicoCadastros(const Sessao& sessao, Banco& banco) override;
    ServicoEstoque* criarServicoEstoque(const Sessao& sessao, Banco& banco) override;

};

#endif 