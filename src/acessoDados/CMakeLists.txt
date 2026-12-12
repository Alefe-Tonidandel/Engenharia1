# DLL da camada de acesso a dados: implementacoes da interface Banco
# (memoria e SQLite via Qt Sql). Depende so da logica (implementa a interface
# definida la) e do Qt Sql.
add_library(acessoDados SHARED
    banco_impl.cpp
    conexao_banco.cpp
    sql_util.cpp
    mappers.cpp
    banco_sqlite.cpp
    criadores_dados.cpp
)
target_include_directories(acessoDados PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_definitions(acessoDados PRIVATE ACESSODADOS_BUILD)
target_link_libraries(acessoDados PUBLIC logicaNegocio Qt6::Sql)
set_target_properties(acessoDados PROPERTIES PREFIX "")
