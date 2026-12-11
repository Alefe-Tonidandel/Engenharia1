# DLL da camada de acesso a dados: implementacoes da interface Banco.
# Depende so da logica (implementa a interface definida la).
add_library(acessoDados SHARED
    banco_impl.cpp
)
target_include_directories(acessoDados PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_definitions(acessoDados PRIVATE ACESSODADOS_BUILD)
target_link_libraries(acessoDados PUBLIC logicaNegocio)
set_target_properties(acessoDados PROPERTIES PREFIX "")
