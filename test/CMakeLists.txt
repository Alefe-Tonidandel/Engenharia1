# Testes unitarios e funcionais (assert): -UNDEBUG garante que eles nunca
# viram no-op, mesmo num build Release.
file(GLOB UNIT_SRC CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/unit/*.cpp)
add_executable(unit_testes ${UNIT_SRC})
# os unitarios testam as classes concretas: so eles enxergam os cabecalhos
# internos da aplicacao e a camada de acesso a dados
target_include_directories(unit_testes PRIVATE ${PROJECT_SOURCE_DIR}/src/app)
target_link_libraries(unit_testes PRIVATE aplicacao acessoDados)
target_compile_options(unit_testes PRIVATE -UNDEBUG)
add_test(NAME unitarios COMMAND unit_testes)

file(GLOB FUNC_SRC CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/funcional/*.cpp)
add_executable(func_testes ${FUNC_SRC})
# funcionais, BDD e GUI: so a aplicacao.dll (e a apresentacao.dll), pelos
# cabecalhos de interface
target_link_libraries(func_testes PRIVATE aplicacao Qt6::Core)
target_compile_options(func_testes PRIVATE -UNDEBUG)
add_test(NAME funcionais COMMAND func_testes)

# Testes de aceitacao (QTest)
find_package(Qt6 REQUIRED COMPONENTS Test)

# BDD: executa os cenarios Gherkin de bdd/features
add_executable(bdd_testes bdd/teste_bdd.cpp bdd/motor_bdd.cpp bdd/motor_bdd.h)
set_target_properties(bdd_testes PROPERTIES AUTOMOC ON)
target_link_libraries(bdd_testes PRIVATE aplicacao Qt6::Test)
target_compile_definitions(bdd_testes PRIVATE
    BDD_FEATURES="${CMAKE_CURRENT_SOURCE_DIR}/bdd/features")
add_test(NAME bdd COMMAND bdd_testes)

# GUI: clica e digita nas telas reais
if(BOMPRECO_GUI)
    add_executable(gui_testes gui/teste_gui.cpp)
    set_target_properties(gui_testes PROPERTIES AUTOMOC ON)
    target_link_libraries(gui_testes PRIVATE aplicacao apresentacao Qt6::Test Qt6::Widgets)
    add_test(NAME gui COMMAND gui_testes)
    set_tests_properties(gui PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
endif()
