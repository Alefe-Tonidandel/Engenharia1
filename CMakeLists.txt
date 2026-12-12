# Bom-Preco - controle de estoque e vendas por lote
# Componentes: bompreco (exe) + apresentacao, aplicacao, logicaNegocio e
# acessoDados (DLLs). O exe e os testes de aceitacao so enxergam interfaces.
cmake_minimum_required(VERSION 3.21)
project(BomPreco VERSION 2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Tipo de build" FORCE)
endif()

# exe e DLLs na mesma pasta: o Windows acha as DLLs sem mexer no PATH
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
# no Linux as .so sao achadas ao lado do executavel, de qualquer diretorio
set(CMAKE_BUILD_RPATH_USE_ORIGIN ON)
set(CMAKE_INSTALL_RPATH "$ORIGIN")
set(CMAKE_BUILD_WITH_INSTALL_RPATH ON)   # o mesmo $ORIGIN no build e na entrega

option(BOMPRECO_CONTADORES_HANDLE
       "Liga os contadores de debug do Handle/Body (usados nos testes)" ON)
option(BOMPRECO_GUI "Compila a camada de apresentacao (Qt) e o executavel" ON)
option(BOMPRECO_TESTES "Compila os testes" ON)

if(BOMPRECO_CONTADORES_HANDLE)
    # precisa ser igual em todos os componentes: o template Handle e inline
    add_compile_definitions(DEBUGING)
endif()

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra)
endif()

if(BOMPRECO_GUI)
    find_package(Qt6 REQUIRED COMPONENTS Sql Widgets)
else()
    find_package(Qt6 REQUIRED COMPONENTS Sql)
endif()

add_subdirectory(src/logicaNegocio)
add_subdirectory(src/acessoDados)
add_subdirectory(src/app)
if(BOMPRECO_GUI)
    add_subdirectory(src/apresentacao)
endif()

if(BOMPRECO_TESTES)
    enable_testing()
    add_subdirectory(test)
endif()

# ---- pasta de entrega: exe + DLLs, sem nenhum codigo-fonte ----
#   cmake --install build --prefix entrega
# gera entrega/bin com o executavel e as DLLs do projeto. No Windows o script
# do Qt (windeployqt) tambem copia as DLLs do Qt e os plugins (janela, SQLite),
# entao a pasta roda em qualquer Windows, sem Qt instalado.
if(BOMPRECO_GUI)
    install(TARGETS bompreco apresentacao aplicacao logicaNegocio acessoDados
            RUNTIME DESTINATION bin
            LIBRARY DESTINATION bin)
    if(WIN32)
        if(Qt6_VERSION VERSION_GREATER_EQUAL 6.5)
            qt_generate_deploy_app_script(TARGET bompreco
                OUTPUT_SCRIPT deploy_script
                NO_UNSUPPORTED_PLATFORM_ERROR)
        else()
            qt_generate_deploy_app_script(TARGET bompreco
                FILENAME_VARIABLE deploy_script
                NO_UNSUPPORTED_PLATFORM_ERROR)
        endif()
        install(SCRIPT ${deploy_script})
    endif()
endif()

find_package(Doxygen)
if(DOXYGEN_FOUND)
    add_custom_target(docs
        COMMAND ${DOXYGEN_EXECUTABLE} ${CMAKE_SOURCE_DIR}/Doxyfile
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        COMMENT "Gerando a documentacao Doxygen em docs/html")
endif()
