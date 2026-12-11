/**
 * @file handle_body.h
 * @brief Template do idioma Handle/Body (padrao "Bridge"), com contadores de debug.
 * @details Baseado no template fornecido pelo professor (handleBodySemDebug.h,
 *          Prof. Tiago Garcia de Senna Carneiro - UFOP). A classe Body foi
 *          baseada na classe teCounted (TerraLib).
 *
 * Como usar (Sprint 8):
 *  - a interface continua uma classe abstrata pura (ex.: Produto);
 *  - o estado e a logica vao para um "corpo":    class ProdutoBody : public Body
 *  - a classe concreta vira o "handle":          class ProdutoImpl : public Produto,
 *                                                                    public Handle<ProdutoBody>
 *    e cada metodo da interface so delega para pImpl_.
 *
 * Copiar ou atribuir um handle NAO copia o corpo: os dois handles passam a
 * compartilhar o mesmo corpo (contagem de referencias). O corpo e destruido
 * quando o ultimo handle que aponta para ele e destruido.
 *
 * Alteracoes em relacao ao template original:
 *  - construtor protegido Handle(T*) para criar o corpo com parametros
 *    (o original so tinha o construtor padrao, que faz "new T");
 *  - refCount() publico no handle, para os testes verificarem o compartilhamento;
 *  - contadores de handles/corpos criados e destruidos (como em SistemaImpl.h).
 */
#ifndef HANDLE_BODY_H
#define HANDLE_BODY_H

#include "logica_global.h"

// Os contadores de debug so existem quando DEBUGING esta definido. Quem liga
// e o CMake (opcao BOMPRECO_CONTADORES_HANDLE), igual para todos os
// componentes; antes este header forcava DEBUGING sempre, ate em producao.
#ifdef DEBUGING
// definidos em handle_body.cpp e exportados pela DLL logicaNegocio
extern LOGICA_API int numHandleCreated;  ///< handles criados (qualquer construtor)
extern LOGICA_API int numHandleDeleted;  ///< handles destruidos
extern LOGICA_API int numBodyCreated;    ///< corpos criados
extern LOGICA_API int numBodyDeleted;    ///< corpos destruidos (refCount chegou a zero)
#endif

/**
 * @brief Handle: guarda um ponteiro para o corpo e controla as referencias
 * @tparam T classe do corpo (deve derivar de Body)
 */
template <class T>
class Handle {
public:
    /// Construtor padrao: cria um corpo com o construtor padrao de T
    Handle() {
        pImpl_ = new T;
        pImpl_->attach();
#ifdef DEBUGING
        numHandleCreated++;
#endif
    }

    /// Destrutor: solta a referencia (o corpo se apaga se for a ultima)
    virtual ~Handle() {
        pImpl_->detach();
#ifdef DEBUGING
        numHandleDeleted++;
#endif
    }

    /**
     * @brief Construtor de copia: compartilha o corpo de hd
     * @param hd handle copiado
     */
    Handle(const Handle& hd) : pImpl_(hd.pImpl_) {
        pImpl_->attach();
#ifdef DEBUGING
        numHandleCreated++;
#endif
    }

    /**
     * @brief Atribuicao: passa a compartilhar o corpo de hd e solta o antigo
     * @param hd handle atribuido
     * @return este handle
     */
    Handle& operator=(const Handle& hd) {
        if (this != &hd) {
            hd.pImpl_->attach();
            pImpl_->detach();
            pImpl_ = hd.pImpl_;
        }
        return *this;
    }

    /// @return quantos handles compartilham o corpo deste handle
    int refCount() const { return pImpl_->refCount(); }

protected:
    /**
     * @brief Cria o handle a partir de um corpo ja construido (com parametros)
     * @param corpo corpo alocado com new; o handle passa a referencia-lo
     */
    explicit Handle(T* corpo) : pImpl_(corpo) {
        pImpl_->attach();
#ifdef DEBUGING
        numHandleCreated++;
#endif
    }

    T* pImpl_; ///< referencia para a implementacao (corpo)
};

/**
 * @brief Body: base dos corpos, com contagem de referencias
 */
class Body {
public:
    /// Construtor: zero referencias enquanto o objeto e construido
    Body() : refCount_(0) {
#ifdef DEBUGING
        numBodyCreated++;
#endif
    }

    /// Aumenta o numero de referencias a este objeto
    void attach() { refCount_++; }

    /// Diminui o numero de referencias; se chegar a zero, destroi o objeto
    void detach() {
        if (--refCount_ == 0) {
            delete this;
#ifdef DEBUGING
            numBodyDeleted++;
#endif
        }
    }

    /// @return numero de referencias a este objeto
    int refCount() const { return refCount_; }

    /// Destrutor
    virtual ~Body() {}

private:
    Body(const Body&);            ///< copia nao permitida (nao implementada)
    /// atribuicao nao permitida (nao implementada)
    /// @return nada: nunca e chamada
    Body& operator=(const Body&);

    int refCount_; ///< numero de handles que apontam para este corpo
};

#endif
