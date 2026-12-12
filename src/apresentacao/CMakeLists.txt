# DLL da camada de apresentacao: telas Qt (Qt Designer, pasta ui) e o
# controlador da sessao. So conhece as interfaces da logica; nunca a camada de
# acesso a dados.
add_library(apresentacao SHARED
    formatacao.cpp
    interface_grafica.cpp
    controlador_sessao.cpp
    tela_cadastro_produto.cpp
    tela_entrada_estoque.cpp
    tela_caixa.cpp
    tela_consulta_estoque.cpp
    tela_indicadores.cpp
    janela_principal.cpp
    controlador_sessao.h
    tela_cadastro_produto.h
    tela_entrada_estoque.h
    tela_caixa.h
    tela_consulta_estoque.h
    tela_indicadores.h
    janela_principal.h
    ui/tela_cadastro_produto.ui
    ui/tela_entrada_estoque.ui
    ui/tela_caixa.ui
    ui/tela_consulta_estoque.ui
    ui/tela_indicadores.ui
    ui/janela_principal.ui
)
set_target_properties(apresentacao PROPERTIES
    PREFIX ""
    AUTOMOC ON
    AUTOUIC ON
    AUTOUIC_SEARCH_PATHS ${CMAKE_CURRENT_SOURCE_DIR}/ui)
target_include_directories(apresentacao PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_definitions(apresentacao PRIVATE APRESENTACAO_BUILD)
target_link_libraries(apresentacao PUBLIC logicaNegocio Qt6::Widgets)
