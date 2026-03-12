#include "scheduler_common.hpp"
#include <fstream>
#include <sstream>

static std::string trim_copy(std::string s) {
    s.erase(remove_if(s.begin(), s.end(), ::isspace), s.end());
    return s;
}

static void parse_process_row(const std::string& line, Instance& ins) {
    std::stringstream ss(line);
    std::string lab, bt, at, q, pr;
    std::getline(ss, lab, ';'); std::getline(ss, bt, ';');
    std::getline(ss, at,  ';'); std::getline(ss, q,  ';');
    std::getline(ss, pr,  ';');

    lab = trim_copy(lab);
    bt  = trim_copy(bt);
    at  = trim_copy(at);
    q   = trim_copy(q);
    pr  = trim_copy(pr);

    if (lab.empty() || bt.empty() || at.empty() || q.empty() || pr.empty())
        throw std::runtime_error("Fila de proceso inválida: " + line);

    ins.labels.push_back(lab);
    ins.BT.push_back(std::stoi(bt));
    ins.AT.push_back(std::stoi(at));
    ins.Q.push_back(std::stoi(q));
    ins.P.push_back(std::stoi(pr));
}

static Instance parse_input(const std::string& path, int& quantum) {
    std::ifstream fin(path);
    if (!fin.is_open()) throw std::runtime_error("No se pudo abrir: " + path);

    Instance ins;
    std::string line;
    bool firstMeaningful = true;
    quantum = -1;

    while (std::getline(fin, line)) {
        if (line.empty()) continue;
        std::string line_trim_ws = line;
        line_trim_ws.erase(remove_if(line_trim_ws.begin(), line_trim_ws.end(),
                                     [](unsigned char c){ return c==' ' || c=='\t' || c=='\r'; }),
                           line_trim_ws.end());
        if (line_trim_ws.empty() || line_trim_ws[0] == '#') continue;

        if (firstMeaningful) {
            std::string s = trim_copy(line);
            if (s.find(';') == std::string::npos) {
                try {
                    int qv = std::stoi(s);
                    quantum = std::max(1, qv);
                } catch (...) {
                    throw std::runtime_error("La primera línea debe ser el quantum (entero) o una fila de proceso válida.");
                }
                firstMeaningful = false;
                continue;
            } else {
                quantum = 5;
                firstMeaningful = false;
                parse_process_row(line, ins);
                continue;
            }
        } else {
            parse_process_row(line, ins);
        }
    }

    if (ins.AT.empty())
        throw std::runtime_error("No se encontraron procesos en el archivo.");
    if (quantum <= 0) quantum = 5; 

    return ins;
}

int main(int argc, char* argv[]) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    if (argc < 2) {
        std::cerr << "Uso: " << argv[0] << " <archivo_entrada.txt>\n";
        return 1;
    }

    try {
        int quantum = -1;
        Instance ins = parse_input(argv[1], quantum);

        RunResult r1 = simulate_fcfs(ins);
        print_table(r1, "FCFS / FIFO");

        RunResult r2 = simulate_sjf(ins);
        print_table(r2, "SJF (no expropiativo)");

        RunResult r3 = simulate_psjf(ins);
        print_table(r3, "PSJF / STCF (expropiativo)");

        RunResult r4 = simulate_rr(ins, quantum);
        print_table(r4, std::string("Round Robin (q=") + std::to_string(quantum) + ")");

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
