#include <iostream>
#include <vector>
#include <fstream>
#include <map>
#include <unordered_map>
#include <queue>
#include <set>
#include <algorithm>
using namespace std;

struct Node {
    string MID;
    vector<Node*> adj;
    vector<string> relation;
    string name;  
    bool name_set = false; 
};

map<string, Node*> graph_map = {};

unordered_map<string, string> mid_to_name;

void loadGraph(const string& freebase_file, const string& mid2name_file) {
    ifstream infile(freebase_file);

    if (!infile.is_open()) {
        cerr << "Error opening file: " << freebase_file << endl;
        return;
    }

    string line;
    while (getline(infile, line)) {
        string ent1 = line.substr(0, line.find("\t"));
        string remain = line.substr(line.find("\t") + 1);
        string relationship = remain.substr(0, remain.find("\t"));
        remain = remain.substr(remain.find("\t") + 1);
        string ent2 = remain.substr(0, remain.find("\t"));

        Node* ent1_node, * ent2_node;

        if (graph_map.find(ent1) == graph_map.end()) {
            ent1_node = new Node;
            ent1_node->MID = ent1;
            graph_map[ent1] = ent1_node;
        }
        else {
            ent1_node = graph_map[ent1];
        }

        if (graph_map.find(ent2) == graph_map.end()) {
            ent2_node = new Node;
            ent2_node->MID = ent2;
            graph_map[ent2] = ent2_node;
        }
        else {
            ent2_node = graph_map[ent2];
        }

        ent1_node->adj.push_back(ent2_node);
        ent1_node->relation.push_back(relationship);

        ent2_node->adj.push_back(ent1_node);
        ent2_node->relation.push_back(relationship);
    }

    infile.close();

    ifstream infile2(mid2name_file);

    if (!infile2.is_open()) {
        cerr << "Error opening file: " << mid2name_file << endl;
        return;
    }

    while (getline(infile2, line)) {
        string MID = line.substr(0, line.find("\t"));
        string remain = line.substr(line.find("\t") + 1);
        string name = remain.substr(0, remain.find("\t"));

        mid_to_name[MID] = name;

        if (graph_map.find(MID) != graph_map.end() && !graph_map[MID]->name_set) {
            graph_map[MID]->name = name;
            graph_map[MID]->name_set = true; 
        }
    }

    infile2.close();
}

void printNeighbors(const string& MID) {
    if (graph_map.find(MID) == graph_map.end()) {
        cerr << "MID not found in graph: " << MID << endl;
        return;
    }

    Node* node = graph_map[MID];
    cout << "Neighbors of " << MID << " (" << node->name << "):" << endl;
    for (size_t i = 0; i < node->adj.size(); ++i) {
        cout << node->adj[i]->MID << " (" << node->adj[i]->name << ")" << endl;
    }
    cout << "Total number of neighbors: " << node->adj.size() << endl; 
}

void printTopCentralEntities() {
    vector<pair<string, int>> degree_list;

    for (const auto& pair : graph_map) {
        degree_list.push_back({ pair.first, pair.second->adj.size() });
    }

    
    sort(degree_list.begin(), degree_list.end(), [](const pair<string, int>& a, const pair<string, int>& b) {
        return a.second > b.second;
        });

    cout << "Top 10 central entities:" << endl;

    for (size_t i = 0; i < 10 && i < degree_list.size(); ++i) {
        string mid = degree_list[i].first;
        int degree = degree_list[i].second;
        string name = mid_to_name.count(mid) ? mid_to_name[mid] : "Name not found";

        cout << mid << " (" << name << ") with degree " << degree << endl;
    }
}

void printShortestPath(const string& MID1, const string& MID2) {
    if (graph_map.find(MID1) == graph_map.end() || graph_map.find(MID2) == graph_map.end()) {
        cerr << "One or both MIDs not found in graph." << endl;
        return;
    }

    map<string, string> parent;
    queue<string> q;
    set<string> visited;

    q.push(MID1);
    visited.insert(MID1);
    parent[MID1] = "";

    while (!q.empty()) {
        string current = q.front();
        q.pop();

        if (current == MID2) {
            vector<string> path;
            for (string at = MID2; at != ""; at = parent[at]) {
                path.push_back(at);
            }
            reverse(path.begin(), path.end());

            cout << "Shortest distance: " << path.size() - 1 << endl;
            for (const string& node : path) {
                cout << node << " (" << mid_to_name[node] << ")" << endl;
            }
            return;
        }

        for (Node* neighbor : graph_map[current]->adj) {
            if (visited.find(neighbor->MID) == visited.end()) {
                q.push(neighbor->MID);
                visited.insert(neighbor->MID);
                parent[neighbor->MID] = current;
            }
        }
    }

    cout << "No path found from " << MID1 << " to " << MID2 << endl;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cerr << "Usage: " << argv[0] << " <part> [MID1] [MID2]" << endl;
        return 1;
    }

    string part = argv[1];

    loadGraph("freebase.tsv", "mid2name.tsv");

    if (part == "part1" && argc == 3) {
        string MID1 = argv[2];
        printNeighbors(MID1);
    }
    else if (part == "part2") {
        printTopCentralEntities();
    }
    else if (part == "part3" && argc == 4) {
        string MID1 = argv[2];
        string MID2 = argv[3];
        printShortestPath(MID1, MID2);
    }
    else {
        cerr << "Invalid arguments" << endl;
        return 1;
    }

    return 0;
}
