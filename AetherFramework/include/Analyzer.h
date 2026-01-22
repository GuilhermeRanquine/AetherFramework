#ifndef ANALYZER_H
#define ANALYZER_H

// Bibliotecas do C++
#include <string>
#include <vector>
#include <iostream>

// Bibliotecas do ROOT (CERN)
#include "TFile.h"
#include "TTree.h"
#include "TH1F.h"

class Analyzer {
public:
    // Construtor e Destrutor
    Analyzer();
    virtual ~Analyzer();

    // Métodos que o main.cpp chama
    void Init(const std::string& filepath);
    void Loop();
    void Save(const std::string& output);

private:
    TFile* m_file;
    TTree* m_tree;

    // Variáveis para ler os dados do ATLAS (13 TeV)
    // Vetores para propriedades das partículas (pt, eta, phi, E)
    std::vector<float>* m_lep_pt;
    std::vector<float>* m_lep_eta;
    std::vector<float>* m_lep_phi;
    std::vector<float>* m_lep_E;

    // CORREÇÃO AQUI: Mudamos de vector<int>* para UInt_t (Inteiro sem sinal)
    UInt_t m_lep_n; 
    
    // Histogramas
    TH1F* h_lep_pt;
    TH1F* h_lep_n;
};

#endif // ANALYZER_H