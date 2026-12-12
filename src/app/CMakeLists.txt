# aplicacao: a camada de aplicacao, entregue como DLL (aplicacao.dll).
# Contem as fabricas concretas (familias memoria e SQLite), a escolha das
# regras de negocio (RegrasAplicacao, inversao de controle) e a carga inicial.
# So o cabecalho de interface/ (aplicacao.h) e publico: quem usa a DLL (o
# executavel e os testes funcionais, BDD e de GUI) so enxerga interfaces.
add_library(aplicacao SHARED
    aplicacao.cpp
    criadores_servicos.cpp
    fabrica_memoria.cpp
    fabrica_sqlite.cpp
    dados_iniciais.cpp
)
target_include_directories(aplicacao
    PUBLIC  ${CMAKE_CURRENT_SOURCE_DIR}/interface
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_definitions(aplicacao PRIVATE APLICACAO_BUILD)
# logica: so as interfaces sao repassadas; acessoDados fica escondida
target_link_libraries(aplicacao PUBLIC logicaNegocio PRIVATE acessoDados)
set_target_properties(aplicacao PROPERTIES PREFIX "")

if(BOMPRECO_GUI)
    # o executavel: so inclui aplicacao.h e interface_grafica.h
    add_executable(bompreco WIN32 main.cpp)
    target_link_libraries(bompreco PRIVATE aplicacao apresentacao Qt6::Widgets)
endif()
