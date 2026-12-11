# DLL da camada de apresentacao: telas Qt (Qt Designer) e seus controladores.
# So conhece as interfaces da logica; nunca a camada de acesso a dados.
add_library(apresentacao SHARED
    janela_principal.cpp
    janela_principal.h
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
