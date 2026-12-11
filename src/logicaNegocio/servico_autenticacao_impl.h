/**
 * @file servico_autenticacao_impl.h
 * @brief ServicoAutenticacaoBody (corpo) e ServicoAutenticacaoImpl (handle)
 */
#ifndef SERVICO_AUTENTICACAO_IMPL_H
#define SERVICO_AUTENTICACAO_IMPL_H

#include "logica_global.h"
#include "servico_autenticacao.h"
#include "banco.h"
#include "handle_body.h"

/**
 * @brief Corpo do servico de autenticacao
 * @details Guarda um ponteiro NAO-proprietario para o Banco.
 */
class LOGICA_API ServicoAutenticacaoBody : public Body {
public:
    ServicoAutenticacaoBody();                     ///< sem banco: nenhum login funciona
    explicit ServicoAutenticacaoBody(Banco& banco); ///< recebe o repositorio
    ~ServicoAutenticacaoBody();                    ///< destrutor

    /// @see ServicoAutenticacao::entrar
    Resultado<std::shared_ptr<Sessao> > entrar(const std::string& login,
                                               const std::string& senha);
private:
    Banco* banco_; ///< repositorio com os usuarios
};

/**
 * @brief Implementacao concreta de ServicoAutenticacao (handle)
 */
class LOGICA_API ServicoAutenticacaoImpl : public ServicoAutenticacao,
                                           public Handle<ServicoAutenticacaoBody> {
public:
    ServicoAutenticacaoImpl();                     ///< sem banco
    explicit ServicoAutenticacaoImpl(Banco& banco); ///< injecao do repositorio
    ServicoAutenticacaoImpl(const ServicoAutenticacaoImpl& o);            ///< compartilha o corpo
    ServicoAutenticacaoImpl& operator=(const ServicoAutenticacaoImpl& o); ///< compartilha o corpo
    ~ServicoAutenticacaoImpl();                    ///< destrutor

    Resultado<std::shared_ptr<Sessao> > entrar(const std::string& login,
                                               const std::string& senha) override;

    /**
     * @brief Hash da senha que fica guardado no Banco
     * @details FNV-1a de 64 bits sobre "bompreco:<login>:<senha>" (o login
     *          serve de sal), em hexadecimal. Evita guardar a senha em texto,
     *          mas NAO e um hash criptografico: num sistema real usar
     *          bcrypt/Argon2.
     * @param login login do usuario
     * @param senha senha em texto
     * @return 16 digitos hexadecimais
     */
    static std::string calcularHash(const std::string& login, const std::string& senha);
};

#endif
