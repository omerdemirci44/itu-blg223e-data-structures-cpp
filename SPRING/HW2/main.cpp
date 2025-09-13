
// BLG223E HW2 — STL YOK (sadece iostream, string, cstdlib)
// Derleme:   g++ -std=c++17 -O2 -Wall main.cpp -o main
// Çalýþtýrma:
//   ./main part1 <max_level>
//   ./main part2 pikachu
//   ./main part2 blastoise
//
// Notlar:
// - PP kapýsý: PP yetersizse atak üretilmez (skip +100 PP).
// - FirstUsage: attack.first > level ise bu seviyede kullanýlamaz.
// - part1: sadece SON KATMAN yazdýrýlýr (level == max_level).
// - part2: en kýsa kazanma yolu BFS ile bulunur; yol ve olasýlýk basýlýr.
// - Varsayýlan HP 200/200; dokümandaki RAM notuna uygun. (273/361 kullanýmý da mümkün.) 

#include <iostream>
#include <string>
#include <cstdlib>
#include "doublelinklist.h"

using namespace std;

struct Attack {
private:
    string name;
    int pp;        // maliyet: negatif; skip için pozitif
    int accuracy;  // 0..100
    int damage;
    int first;     // kullanýlabileceði ilk seviye (0 tabanlý)

public:
    Attack(const string&, int, int, int, int);
    int getFirst() const { return first; }
    int getAccuracy() const { return accuracy; }
    int getDamage() const { return damage; }
    int getPP() const { return pp; }
    string getName() const { return name; }
    void setPP(int p) { pp = p; }
    void setDamage(int d) { damage = d; }
};

Attack::Attack(const string& nm, int p, int a, int d, int f)
: name(nm), pp(p), accuracy(a), damage(d), first(f) {}

struct Pokemon {
private:
    int pp;
    int hp;
    string name;
    DoublyList<Attack*> attacks;

public:
    Pokemon(const string& n, int P, int H): pp(P), hp(H), name(n) {}
    string getName() const { return name; }
    void addAttack(Attack* a) { attacks.addBack(a); }
    void set(char which, int val) { if (which=='p') pp += val; else hp -= val; } // 'p': PP += val; 'h': HP -= val
    int getHP() const { return hp; }
    int getPP() const { return pp; }
    DoublyList<Attack*>& getAttacks() { return attacks; }
    void reduceHP(int d){ hp -= d; }
};

struct GraphNode {
private:
    Pokemon* pikachu;
    Pokemon* blastoise;
    char status;      // 'P': sýradaki Pikachu; 'B': Blastoise
    int level;
    bool isLeaf;
    double prob;      // kökten buraya kadar olasýlýk
    string attackName;// "slam (hit)" / "(miss)"
    DoublyList<GraphNode*> child;

public:
    GraphNode(Pokemon* p, Pokemon* b, char s, int l, double pr)
      : pikachu(new Pokemon(*p)), blastoise(new Pokemon(*b)),
        status(s), level(l), isLeaf(false), prob(pr) {}
    ~GraphNode(){ delete pikachu; delete blastoise; }

    Pokemon* getPikachu() const { return pikachu; }
    Pokemon* getBlastoise() const { return blastoise; }
    char getStatus() const { return status; }
    int getLevel() const { return level; }
    bool getIsLeaf() const { return isLeaf; }
    double getProb() const { return prob; }
    string getAttackName() const { return attackName; }
    DoublyList<GraphNode*>& getChildren() { return child; }

    void setLeaf(bool v){ isLeaf = v; }
    void setProb(double p){ prob = p; }
    void setAttackName(const string& s){ attackName = s; }
};

struct State {
    int pHP, pPP, bHP, bPP, level;
    char turn;
    State(){}
    State(int php,int ppp,int bhp,int bpp,int lvl,char t)
      : pHP(php), pPP(ppp), bHP(bhp), bPP(bpp), level(lvl), turn(t) {}
    bool operator==(const State& o) const {
        return pHP==o.pHP && pPP==o.pPP && bHP==o.bHP && bPP==o.bPP && level==o.level && turn==o.turn;
    }
};

// STL olmadan visited kümesi
struct CustomSet {
    DoublyList<State> bag;
    bool contains(const State& s){
        for(int i=0;i<bag.elemcount;i++){ State x = bag.get(i); if (x==s) return true; }
        return false;
    }
    void insert(const State& s){ bag.addBack(s); }
};

struct QueueElement {
    GraphNode* node;
    string path;
    QueueElement(GraphNode* n, const string& p): node(n), path(p) {}
};

struct Graph {
private:
    GraphNode* root;
    int maxLevel;
    CustomSet visited;

public:
    Graph(Pokemon* pikachu, Pokemon* blastoise, int maxLevel)
      : root(new GraphNode(pikachu, blastoise, 'P', 0, 1.0)), maxLevel(maxLevel) { buildTree(root); }
    ~Graph(){ deleteTree(root); }

    void buildTree(GraphNode*);
    void deleteTree(GraphNode* cur){
        if (!cur) return;
        for(int i=0;i<cur->getChildren().elemcount;i++) deleteTree(cur->getChildren().get(i));
        delete cur;
    }
    void printLastLayerOnly() const { printLastLayerOnly(root); }
    void printLastLayerOnly(GraphNode* cur) const {
        if (!cur) return;
        if (cur->getLevel()==maxLevel) {
            cout << "P_HP:" << cur->getPikachu()->getHP()
                 << " P_PP:" << cur->getPikachu()->getPP()
                 << " B_HP:" << cur->getBlastoise()->getHP()
                 << " B_PP:" << cur->getBlastoise()->getPP()
                 << " PROB:" << cur->getProb() << "\n";
            return;
        }
        for (int i=0;i<cur->getChildren().elemcount;i++)
            printLastLayerOnly(cur->getChildren().get(i));
    }

    void findShortestWinningPathForPikachu();
    void findShortestWinningPathForBlastoise();
};

static bool hasPPforAttack(int curPP, int atkPP){
    // atkPP < 0 -> maliyet; curPP + atkPP >= 0 olmalý
    // atkPP > 0 -> skip benzeri; serbest
    if (atkPP >= 0) return true;
    return (curPP + atkPP) >= 0;
}

void Graph::buildTree(GraphNode* current)
{
    // Yaprak durumu
    if (current->getLevel() >= maxLevel ||
        current->getPikachu()->getHP() <= 0 ||
        current->getBlastoise()->getHP() <= 0) {
        current->setLeaf(true);
        return;
    }

    // Visited imzasý (level + sýra dahil)
    State curS(current->getPikachu()->getHP(), current->getPikachu()->getPP(),
               current->getBlastoise()->getHP(), current->getBlastoise()->getPP(),
               current->getLevel(), current->getStatus());
    if (visited.contains(curS)) return;
    visited.insert(curS);

    DoublyList<Attack*>* attacks = 0;
    if (current->getStatus()=='P') attacks = &current->getPikachu()->getAttacks();
    else                           attacks = &current->getBlastoise()->getAttacks();

    // Uygun atak sayýsý (eþit seçilme için)
    int K = 0;
    for (int i=0;i<attacks->elemcount;i++){
        Attack* a = attacks->get(i);
        int curPP = (current->getStatus()=='P') ? current->getPikachu()->getPP()
                                                : current->getBlastoise()->getPP();
        if (a->getFirst() <= current->getLevel() && hasPPforAttack(curPP, a->getPP()))
            K++;
    }
    if (K==0){ current->setLeaf(true); return; }

    for (int i=0;i<attacks->elemcount;i++){
        Attack* atk = attacks->get(i);
        if (atk->getFirst() > current->getLevel()) continue;

        int curPP = (current->getStatus()=='P') ? current->getPikachu()->getPP()
                                                : current->getBlastoise()->getPP();
        if (!hasPPforAttack(curPP, atk->getPP())) continue;

        double hitProb  = atk->getAccuracy() / 100.0;
        double missProb = 1.0 - hitProb;
        int attackPP    = atk->getPP();

        // HIT dalý
        if (hitProb > 0.0){
            GraphNode* h = new GraphNode(current->getPikachu(), current->getBlastoise(),
                                         (current->getStatus()=='P')? 'B':'P',
                                         current->getLevel()+1, current->getProb() * (hitProb / K));
            h->setAttackName(atk->getName() + " (hit)");
            if (current->getStatus()=='P'){
                h->getPikachu()->set('p', attackPP);
                h->getBlastoise()->set('h', atk->getDamage());
            } else {
                h->getBlastoise()->set('p', attackPP);
                h->getPikachu()->set('h', atk->getDamage());
            }
            current->getChildren().addBack(h);
            buildTree(h);
        }

        // MISS dalý
        if (missProb > 0.0){
            GraphNode* m = new GraphNode(current->getPikachu(), current->getBlastoise(),
                                         (current->getStatus()=='P')? 'B':'P',
                                         current->getLevel()+1, current->getProb() * (missProb / K));
            m->setAttackName(atk->getName() + " (miss)");
            if (current->getStatus()=='P'){
                m->getPikachu()->set('p', attackPP); // isabet yok: sadece PP deðiþir
            } else {
                m->getBlastoise()->set('p', attackPP);
            }
            current->getChildren().addBack(m);
            buildTree(m);
        }
    }
}

// BFS: Pikachu kazanýrsa en kýsa yol
void Graph::findShortestWinningPathForPikachu(){
    DoublyList<QueueElement*> q;
    q.addBack(new QueueElement(root, ""));
    while(q.elemcount>0){
        QueueElement* e = q.get(0); q.removeFront();
        GraphNode* cur = e->node; string path = e->path; delete e;

        if (cur->getBlastoise()->getHP()<=0 || cur->getBlastoise()->getPP()<=0){
            cout << path;
            cout << "Level count: " << cur->getLevel() << "\n";
            cout << "Probability: " << cur->getProb() << "\n";
            return;
        }
        for (int i=0;i<cur->getChildren().elemcount;i++){
            GraphNode* ch = cur->getChildren().get(i);
            string nm = ch->getAttackName();
            bool miss = (nm.find("(miss)") != string::npos);
            int ppos = (int)nm.find(" (");
            if (ppos != (int)string::npos) nm = nm.substr(0, ppos);
            string eff = miss ? "not effective" : "effective";
            string who = (cur->getStatus()=='P')? "Pikachu used " : "Blastoise used ";
            q.addBack(new QueueElement(ch, path + who + nm + ": " + eff + "\n"));
        }
    }
    cout << "No winning path found.\n";
}

// BFS: Blastoise kazanýrsa en kýsa yol
void Graph::findShortestWinningPathForBlastoise(){
    DoublyList<QueueElement*> q;
    q.addBack(new QueueElement(root, ""));
    while(q.elemcount>0){
        QueueElement* e = q.get(0); q.removeFront();
        GraphNode* cur = e->node; string path = e->path; delete e;

        if (cur->getPikachu()->getHP()<=0 || cur->getPikachu()->getPP()<=0){
            cout << path;
            cout << "Level count: " << cur->getLevel() << "\n";
            cout << "Probability: " << cur->getProb() << "\n";
            return;
        }
        for (int i=0;i<cur->getChildren().elemcount;i++){
            GraphNode* ch = cur->getChildren().get(i);
            string nm = ch->getAttackName();
            bool miss = (nm.find("(miss)") != string::npos);
            int ppos = (int)nm.find(" (");
            if (ppos != (int)string::npos) nm = nm.substr(0, ppos);
            string eff = miss ? "not effective" : "effective";
            string who = (cur->getStatus()=='P')? "Pikachu used " : "Blastoise used ";
            q.addBack(new QueueElement(ch, path + who + nm + ": " + eff + "\n"));
        }
    }
    cout << "No winning path found.\n";
}

int main(int argc, char** argv) {
    if (argc < 3) {
        cerr << "Usage:\n  " << argv[0] << " part1 <max_level>\n  "
             << argv[0] << " part2 pikachu|blastoise\n";
        return 1;
    }
    string part = argv[1];

    // Dokümandaki not uyarýnca 200 HP kullanýlabilir. (273/361 de geçerlidir.) :contentReference[oaicite:1]{index=1}
    const int P_HP = 200, B_HP = 200;
    Pokemon* pikachu = new Pokemon("pikachu", 100, P_HP);
    Pokemon* blastoise = new Pokemon("blastoise", 100, B_HP);

    // Pikachu saldýrýlarý
    Attack* thundershock = new Attack("thundershock", -10, 100, 40, 0);
    Attack* skullbash    = new Attack("skullbash",    -15,  70, 50, 0);
    Attack* slam         = new Attack("slam",         -20,  80, 60, 0);
    Attack* pskip        = new Attack("skip",        +100, 100,  0, 2);
    pikachu->addAttack(thundershock);
    pikachu->addAttack(skullbash);
    pikachu->addAttack(slam);
    pikachu->addAttack(pskip);

    // Blastoise saldýrýlarý
    Attack* tackle       = new Attack("tackle",  -10, 100, 30, 0);
    Attack* watergun     = new Attack("watergun",-20, 100, 40, 0);
    Attack* bite         = new Attack("bite",    -25, 100, 60, 0);
    Attack* bskip        = new Attack("skip",   +100, 100,  0, 2);
    blastoise->addAttack(tackle);
    blastoise->addAttack(watergun);
    blastoise->addAttack(bite);
    blastoise->addAttack(bskip);

    if (part == "part1") {
        int max_level = atoi(argv[2]);
        if (max_level <= 0) { cerr << "max_level > 0 olmalý\n"; return 1; }
        Graph g(pikachu, blastoise, max_level);
        g.printLastLayerOnly(); // yalnýzca SON katman
    }
    else if (part == "part2") {
        string who = argv[2];
        // En kýsa yolun garanti bulunmasý için aðacý yeterince derin kuruyoruz.
        Graph g(pikachu, blastoise, 50);
        if (who == "pikachu")        g.findShortestWinningPathForPikachu();
        else if (who == "blastoise") g.findShortestWinningPathForBlastoise();
        else { cerr << "pikachu|blastoise beklenir\n"; return 1; }
    }
    else {
        cerr << "part1|part2 beklenir\n";
        return 1;
    }
    return 0;
}

