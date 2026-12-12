# DLL da camada de logica de negocio: interfaces, entidades, tipos de valor e
# servicos. Nao depende de nenhuma outra camada (nem do Qt).
add_library(logicaNegocio SHARED
    handle_body.cpp
    data.cpp
    dinheiro.cpp
    item_estoque.cpp
    indicadores.cpp
    produto_impl.cpp
    lote_impl.cpp
    venda_impl.cpp
    usuario_impl.cpp
    sessao_impl.cpp
    regras_estoque.cpp
    erro_persistencia.cpp
    catalogo_impl.cpp
    servico_cadastros_impl.cpp
    servico_estoque_impl.cpp
    criadores_logica.cpp
)
target_include_directories(logicaNegocio PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_definitions(logicaNegocio PRIVATE LOGICANEGOCIO_BUILD)
# gera logicaNegocio.dll (sem o prefixo "lib" do MinGW)
set_target_properties(logicaNegocio PROPERTIES PREFIX "")
