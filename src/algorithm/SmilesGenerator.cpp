#include "SmilesGenerator.h"
#include <vector>
#include <map>
#include <set>
#include <algorithm>
#include <iostream>

struct AdjNode {
    int atomId;
    int bondOrder;
};

std::string SmilesGenerator::generate(const Molecule& mol) {
    if (mol.numAtoms() == 0) return "";
    
    int n = mol.numAtoms();
    std::vector<std::vector<AdjNode>> adj(n + 1);
    
    for (const auto& b : mol.getBonds()) {
        if (b.atom1Id > 0 && b.atom1Id <= n && b.atom2Id > 0 && b.atom2Id <= n) {
            adj[b.atom1Id].push_back({b.atom2Id, b.type});
            adj[b.atom2Id].push_back({b.atom1Id, b.type});
        }
    }

    std::vector<bool> visited(n + 1, false);
    std::vector<std::vector<int>> tree(n + 1);
    
    // Identificação de back-edges (fechamento de anéis)
    std::map<std::pair<int, int>, int> backEdges;
    int ringCount = 1;
    
    auto getEdgeKey = [](int u, int v) {
        return std::make_pair(std::min(u, v), std::max(u, v));
    };

    // DFS1: Árvore Geradora e Back-Edges
    auto dfs1 = [&](auto& self, int u, int p) -> void {
        visited[u] = true;
        for (const auto& edge : adj[u]) {
            int v = edge.atomId;
            if (v == p) continue;
            
            if (visited[v]) {
                if (u < v) { // Registrar back edge só uma vez
                    backEdges[getEdgeKey(u, v)] = ringCount++;
                }
            } else {
                tree[u].push_back(v);
                self(self, v, u);
            }
        }
    };

    std::fill(visited.begin(), visited.end(), false);
    
    // DFS1 para lidar com múltiplos componentes se a molécula estiver quebrada
    for (int i = 1; i <= n; ++i) {
        if (!visited[i]) {
            dfs1(dfs1, i, -1);
        }
    }

    std::map<int, bool> ringOpened;
    std::map<int, bool> ringClosed;
    
    // DFS2: Geração da string SMILES
    auto dfs2 = [&](auto& self, int u) -> std::string {
        std::string s = "";
        
        // Simbolo atômico
        std::string sym = mol.getAtoms()[u - 1].type;
        if (sym != "B" && sym != "C" && sym != "N" && sym != "O" && sym != "P" && 
            sym != "S" && sym != "F" && sym != "Cl" && sym != "Br" && sym != "I") {
            s += "[" + sym + "]";
        } else {
            s += sym;
        }

        // Adicionar identificadores de anel (Back-edges ligados a 'u')
        for (const auto& edge : adj[u]) {
            int v = edge.atomId;
            auto key = getEdgeKey(u, v);
            
            if (backEdges.count(key)) {
                int rID = backEdges[key];
                
                if (!ringOpened[rID]) {
                    ringOpened[rID] = true;
                    // Abertura
                    if (rID < 10) s += std::to_string(rID);
                    else s += "%" + std::to_string(rID);
                } else if (!ringClosed[rID]) {
                    ringClosed[rID] = true;
                    // Fechamento - considerar tipo da ligação na back-edge
                    int order = edge.bondOrder;
                    std::string bStr = "";
                    if (order == 2) bStr = "=";
                    else if (order == 3) bStr = "#";
                    
                    s += bStr;
                    if (rID < 10) s += std::to_string(rID);
                    else s += "%" + std::to_string(rID);
                }
            }
        }

        // Processar ramificações (filhos da árvore geradora)
        for (size_t i = 0; i < tree[u].size(); ++i) {
            int v = tree[u][i];
            
            // Encontrar tipo de ligação entre u e v
            int order = 1;
            for (const auto& edge : adj[u]) {
                if (edge.atomId == v) {
                    order = edge.bondOrder;
                    break;
                }
            }
            
            std::string bStr = "";
            if (order == 2) bStr = "=";
            else if (order == 3) bStr = "#";
            
            if (i < tree[u].size() - 1) {
                s += "(" + bStr + self(self, v) + ")"; // Ramificação
            } else {
                s += bStr + self(self, v); // Caminho principal
            }
        }
        
        return s;
    };
    
    // Identificar raízes (nós sem pais na árvore geradora)
    std::vector<int> roots;
    std::vector<int> parentCount(n + 1, 0);
    for (int u = 1; u <= n; ++u) {
        for (int v : tree[u]) {
            parentCount[v]++;
        }
    }
    for (int i = 1; i <= n; ++i) {
        if (parentCount[i] == 0) roots.push_back(i);
    }
    
    std::string result = "";
    for (size_t i = 0; i < roots.size(); ++i) {
        if (i > 0) result += ".";
        result += dfs2(dfs2, roots[i]);
    }

    return result;
}
