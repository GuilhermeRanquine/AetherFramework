cmake_minimum_required(VERSION 3.0)
project(AetherFramework)
set(CMAKE_CXX_STANDARD 17) # Força o padrão C++17 compatível com o ROOT

# 1. Encontrar o pacote ROOT instalado no sistema
#    (Procura as ferramentas de leitura de arquivo, árvores e histogramas)
find_package(ROOT REQUIRED COMPONENTS RIO Tree Hist)

# 2. Dizer ao compilador onde estão os seus arquivos .h (pasta include)
#    e onde estão os cabeçalhos do ROOT
include_directories(${CMAKE_SOURCE_DIR}/include ${ROOT_INCLUDE_DIRS})

# 3. Definir o Executável "AetherApp"
#    Ele precisa do main.cpp E do Analyzer.cpp para funcionar
add_executable(AetherApp src/main.cpp src/Analyzer.cpp)

# 4. Conectar (Linkar) as bibliotecas do ROOT ao seu programa
target_link_libraries(AetherApp ${ROOT_LIBRARIES})