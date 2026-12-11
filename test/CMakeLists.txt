# Os testes usam assert: -UNDEBUG garante que eles nunca viram no-op,
# mesmo num build Release.
file(GLOB UNIT_SRC CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/unit/*.cpp)
add_executable(unit_testes ${UNIT_SRC})
target_link_libraries(unit_testes PRIVATE composicao)
target_compile_options(unit_testes PRIVATE -UNDEBUG)
add_test(NAME unitarios COMMAND unit_testes)

file(GLOB FUNC_SRC CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/funcional/*.cpp)
add_executable(func_testes ${FUNC_SRC})
target_link_libraries(func_testes PRIVATE composicao)
target_compile_options(func_testes PRIVATE -UNDEBUG)
add_test(NAME funcionais COMMAND func_testes)
