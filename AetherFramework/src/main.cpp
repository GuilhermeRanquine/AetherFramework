#include <iostream>
#include <string>
#include <chrono> //Performance measurement
#include "Analyzer.h"

int main(int argc, char* argv[]) {
    std::cout << "================================================" << std::endl;
    std::cout << "        AETHER FRAMEWORK - PHYSICS CORE"          << std::endl;
    std::cout << "================================================" << std::endl;


    auto start_time = std::chrono::high_resolution_clock::now();
    
    std::string input_path = "../data/mc_361100.Wplusenu.exactly2lep.root";
    std::string output_path = "../output/results.root";

    std::cout << "[SYSTEM] Input: " << input_path << std::endl;
    std::cout << "[SYSTEM] Output: " << output_path << std::endl;

    Analyzer app;

    try {
        app.Init(input_path);
        app.Loop();
        app.Save(output_path);
    } catch (const std::exception& e){
        std::cerr << "\n[CRITICAL ERROR]: Exceção detectada: " << e.what() << std::endl;
        return 1;
    }

    auto end_time = std::chrono::high_resolution_clock::now();
    
    std::chrono::duration<double> duration = end_time - start_time;

    std::cout << "================================================" << std::endl;
    std::cout << "   SUCESSO: Análise concluída em " << duration.count() << " segundos." << std::endl;
    std::cout << "================================================" << std::endl;

    return 0;
}