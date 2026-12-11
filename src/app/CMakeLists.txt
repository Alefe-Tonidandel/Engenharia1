# composicao: a fabrica concreta, que conhece as classes das duas camadas.
# Biblioteca estatica: vai para dentro do executavel (e dos testes), nao e
# uma DLL a mais.
add_library(composicao STATIC fabrica_impl.cpp)
target_include_directories(composicao PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(composicao PUBLIC logicaNegocio acessoDados)

if(BOMPRECO_GUI)
    add_executable(bompreco WIN32 main.cpp)
    target_link_libraries(bompreco PRIVATE composicao apresentacao Qt6::Widgets)
endif()
