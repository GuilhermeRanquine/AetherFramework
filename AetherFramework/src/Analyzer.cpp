#include "Analyzer.h"

Analyzer::Analyzer() : m_file(nullptr), m_tree(nullptr), 
                       m_lep_pt(0), m_lep_eta(0), m_lep_phi(0), m_lep_E(0) 
{
    // Inicializamos o contador de léptons como 0
    m_lep_n = 0; 
}

Analyzer::~Analyzer() {
    if (m_file) {
        m_file->Close();
        delete m_file;
    }
}

void Analyzer::Init(const std::string& filepath) {
    std::cout << "[ANALYZER] Conectando ao arquivo: " << filepath << std::endl;
    
    m_file = TFile::Open(filepath.c_str());
    if (!m_file || m_file->IsZombie()) {
        std::cerr << "[ERRO] Nao foi possivel abrir o arquivo!" << std::endl;
        exit(1); 
    }

    // A árvore de dados do ATLAS chama-se "mini"
    m_tree = (TTree*)m_file->Get("mini");
    if (!m_tree) {
        std::cerr << "[ERRO] Tree 'mini' nao encontrada!" << std::endl;
        exit(1);
    }

    // --- CONEXÃO DAS VARIÁVEIS ---
    m_tree->SetBranchAddress("lep_pt", &m_lep_pt);
    m_tree->SetBranchAddress("lep_eta", &m_lep_eta);
    m_tree->SetBranchAddress("lep_phi", &m_lep_phi);
    m_tree->SetBranchAddress("lep_E", &m_lep_E);
    
    // MUDANÇA IMPORTANTE: Passamos o endereço da variável inteira (&m_lep_n)
    m_tree->SetBranchAddress("lep_n", &m_lep_n);

    // --- CRIAÇÃO DOS HISTOGRAMAS ---
    // Histograma 1: Distribuição do Momento Transversal (pT)
    h_lep_pt = new TH1F("h_lep_pt", "Momento Transversal;pT [GeV];Eventos", 100, 0, 200);
    
    // Histograma 2: Número de Léptons por evento
    h_lep_n  = new TH1F("h_lep_n",  "Numero de Leptons;N Leptons;Eventos", 10, 0, 10);
    
    // Desvincula os histogramas do arquivo de entrada (evita que sumam ao fechar o arquivo)
    h_lep_pt->SetDirectory(0);
    h_lep_n->SetDirectory(0);
}

void Analyzer::Loop() {
    if (!m_tree) return;

    Long64_t nEntries = m_tree->GetEntries();
    std::cout << "[ANALYZER] Iniciando loop em " << nEntries << " eventos." << std::endl;

    for (Long64_t i = 0; i < nEntries; i++) {
        m_tree->GetEntry(i);

        // MUDANÇA IMPORTANTE: Usamos o valor direto de m_lep_n
        h_lep_n->Fill(m_lep_n);

        // Loop sobre as partículas (léptons)
        // Usamos m_lep_pt->size() para garantir segurança no acesso ao vetor
        for (size_t j = 0; j < m_lep_pt->size(); j++) {
            // ATLAS entrega pT em MeV. Converter para GeV (/1000)
            float pt_gev = m_lep_pt->at(j) / 1000.0;
            h_lep_pt->Fill(pt_gev);
        }

        // Barra de progresso simples
        if (i % 10000 == 0 && i > 0) {
            std::cout << "\r[PROGRESSO] Evento " << i << " processado..." << std::flush;
        }
    }
    std::cout << "\n[ANALYZER] Loop finalizado." << std::endl;
}

void Analyzer::Save(const std::string& output) {
    // Cria o arquivo de saída
    TFile* outFile = new TFile(output.c_str(), "RECREATE");
    
    // Grava os histogramas
    h_lep_pt->Write();
    h_lep_n->Write();
    
    // Fecha e limpa a memória
    outFile->Close();
    delete outFile;
    
    std::cout << "[ANALYZER] Resultados salvos em " << output << std::endl;
}