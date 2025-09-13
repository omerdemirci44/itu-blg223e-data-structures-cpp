// game.cpp  — BLG223E HW1 nihai çözüm (STL YOK; sadece iostream/string)
// Derleme (Ubuntu/G++):  g++ -std=c++17 -O2 -Wall game.cpp -o game
// Çalýþtýrma:            ./game
//
// Notlar:
// - Stack = DoublyList tabanlý kendi yýðýn yapýmýz (iteratif DFS)
// - Visited = Signature kayýtlarýný DoublyList ile tutup lineer arýyoruz (STL yok)
// - Derin kopya: GameState -> inventory ve rooms listeleri "deep copy"
// - Obje tarama: Hem oda nesneleri, hem envanter (action=2/5 envanteri de destekler)

#include <iostream>
#include <string>
#include "doublelinklist.h"
#include "objects.h"
using namespace std;

// ---------- Yardýmcý: aksiyon adlarý ----------
static const char* ACTION_NAME[6] = {"?","Open","LookAt","PickUp","Misbehave","TalkTo"};

// ---------- Adým kaydý ----------
struct Step {
    int action;            // 1..5
    string objectName;     // rapor için okunabilir ad
    int result;            // advance dönüþü
};

// ---------- Oyun durumu ----------
struct GameState {
    DoublyList<Object*> inventory;
    DoublyList<Room*>   rooms;
    bool lose = false, win = false;
    int room_id = 0;

    void create_init_state();
    int  advance(int action, int objectIndex);
    void print_situation();
};

// ---------- Ýmza (visited için durum özeti) ----------
struct Signature {
    int room_id;
    bool hasClip, hasPermit, hasInfo, hasCoin;
    bool guardInCell;
    bool guardNearToilet;
    int  bookIteration;
};

// ---- Basit yardýmcýlar (STL yok) ----
static int find_book_iteration(const GameState& S) {
    // Cell odasýnda "Book" nesnesini bulup iteration deðeri
    Room* cell = S.rooms.get(0);
    for (int i = 0; i < cell->room_objects.elemcount; ++i) {
        Object* o = cell->room_objects.get(i);
        if (o->objectname == "Book") return o->iteration;
    }
    return 0;
}
static bool room_has(const GameState& S, int rid, const string& name) {
    // objects.h içindeki find_index, DoublyList<Object*> üzerinde isim arýyor
    return find_index(S.rooms.get(rid)->room_objects, name) != -1;
}
static bool inv_has(const GameState& S, const string& name) {
    return check_for_item(const_cast<DoublyList<Object*>&>(S.inventory), name);
}
static Signature make_sig(const GameState& S) {
    Signature sig;
    sig.room_id         = S.room_id;
    sig.hasClip         = inv_has(S,"Clip");
    sig.hasPermit       = inv_has(S,"Toilet permit");
    sig.hasInfo         = inv_has(S,"Toilet info");
    sig.hasCoin         = inv_has(S,"Coin");
    sig.guardInCell     = room_has(S,0,"Guard");
    sig.guardNearToilet = room_has(S,1,"Guard (Near toilet)");
    sig.bookIteration   = find_book_iteration(S);
    return sig;
}
static bool sig_equal(const Signature& a, const Signature& b){
    return a.room_id==b.room_id &&
           a.hasClip==b.hasClip && a.hasPermit==b.hasPermit &&
           a.hasInfo==b.hasInfo && a.hasCoin==b.hasCoin &&
           a.guardInCell==b.guardInCell && a.guardNearToilet==b.guardNearToilet &&
           a.bookIteration==b.bookIteration;
}
static bool visited_contains(DoublyList<Signature*>& vis, const Signature& s) {
    for (Node<Signature*>* p = vis.head; p; p = p->next) {
        if (sig_equal(*p->data, s)) return true;
    }
    return false;
}
static void visited_add(DoublyList<Signature*>& vis, const Signature& s) {
    Signature* ns = new Signature(s);
    vis.addBack(ns);
}

// ---------- Deep-copy yardýmcýlarý (STL yok) ----------
static Object* clone_object(const Object* o){
    Object* n = new Object;
    n->objectname = o->objectname;
    n->iteration  = o->iteration;
    return n;
}
static Room* clone_room(const Room* r){
    Room* nr = new Room;
    nr->roomname = r->roomname;
    for (Node<Object*>* p = r->room_objects.head; p; p = p->next)
        nr->room_objects.addBack(clone_object(p->data));
    return nr;
}
static DoublyList<Object*> clone_obj_list(const DoublyList<Object*>& src){
    DoublyList<Object*> dst;
    for (Node<Object*>* p = src.head; p; p = p->next)
        dst.addBack(clone_object(p->data));
    return dst;
}
static DoublyList<Room*> clone_room_list(const DoublyList<Room*>& src){
    DoublyList<Room*> dst;
    for (Node<Room*>* p = src.head; p; p = p->next)
        dst.addBack(clone_room(p->data));
    return dst;
}
static GameState clone_state(const GameState& s){
    GameState t;
    t.inventory = clone_obj_list(s.inventory);
    t.rooms     = clone_room_list(s.rooms);
    t.lose = s.lose; t.win = s.win; t.room_id = s.room_id;
    return t;
}

// ---------- Step listesi kopyalama (STL yok) ----------
static DoublyList<Step*> clone_steps(const DoublyList<Step*>& src){
    DoublyList<Step*> dst;
    for (Node<Step*>* p = src.head; p; p = p->next){
        Step* ns = new Step;
        *ns = *p->data;
        dst.addBack(ns);
    }
    return dst;
}

// ---------- Iteratif DFS için Stack düðümü ----------
struct NodeState {
    GameState s;
    DoublyList<Step*> path;
};

// ----------------- Orijinal oyun mantýðý -----------------
int GameState::advance(int action, int object){
    int result = 0;
    if(action == 1){
        if (object < rooms.get(room_id)->room_objects.elemcount){
            if (room_id == 1 && rooms.get(room_id)->room_objects.get(object)->objectname == "Door"){
                room_id = 0; return 13;
            } else if (room_id == 0 &&
                       find_index(rooms.get(room_id)->room_objects, "Guard") == -1 &&
                       check_for_item(inventory,"Clip") &&
                       rooms.get(room_id)->room_objects.get(object)->objectname == "Cell door"){
                cout << "The guard is not here. I can open the cell door." << endl;
                room_id = 1; return 14;
            } else if (room_id == 0 &&
                       find_index(rooms.get(0)->room_objects, "Guard") == -1 &&
                       find_index(rooms.get(1)->room_objects, "Guard (Near toilet)") == -1 &&
                       rooms.get(room_id)->room_objects.get(object)->objectname == "Exit door"){
                cout << "The guard is not here. I can open the main exit door." << endl;
                room_id = 2; return 15;
            } else if (room_id == 2 &&
                       rooms.get(room_id)->room_objects.get(object)->objectname == "Exit door"){
                cout << "I may return back..." << endl;
                room_id = 0; return 16;
            } else {
                cout << "I cannot open " << rooms.get(room_id)->room_objects.get(object)->objectname << endl;
            }
        }
        return 0;
    } else if (action == 2){
        if (object < rooms.get(room_id)->room_objects.elemcount)
            result = rooms.get(room_id)->room_objects.get(object)->LookAt(inventory);
        else
            result = inventory.get(object - rooms.get(room_id)->room_objects.elemcount)->LookAt(inventory);
    } else if (action == 3){
        if (object < rooms.get(room_id)->room_objects.elemcount){
            result = rooms.get(room_id)->room_objects.get(object)->PickUp(inventory);
            if (result == 7) rooms.get(room_id)->room_objects.remove(object);
        }
    } else if (action == 4){
        if (object < rooms.get(room_id)->room_objects.elemcount){
            result = rooms.get(room_id)->room_objects.get(object)->Misbehave(inventory);
            if      (result == 8) room_id = 1;
            else if (result == -1) lose = 1;
            else if (result == 9){
                rooms.get(room_id)->room_objects.remove(find_index(rooms.get(room_id)->room_objects,"Guard"));
                Object* newg = new Object; newg->objectname = "Guard (Near toilet)";
                rooms.get(1)->room_objects.addBack(newg);
            } else if (result == 10){
                rooms.get(room_id)->room_objects.remove(find_index(rooms.get(room_id)->room_objects,"Guard (Near toilet)"));
            }
        }
    } else if (action == 5){
        if (object < rooms.get(room_id)->room_objects.elemcount)
            result = rooms.get(room_id)->room_objects.get(object)->TalkTo(inventory);
        if (result == -1) lose = 1;
        if (result == 12) win  = 1;
    }
    return result;
}

void GameState::print_situation(){
    cout << "********************************************\n";
    cout << "You are in " << rooms.get(room_id)->roomname << "\n";
    cout << "The objects in the room are: ";
    for(int i=0;i<rooms.get(room_id)->room_objects.elemcount;i++)
        cout << i << "- " << rooms.get(room_id)->room_objects.get(i)->objectname << " ";
    cout << "\nThe objects in the inventory are: ";
    for(int i=0;i<inventory.elemcount;i++)
        cout << rooms.get(room_id)->room_objects.elemcount + i << "- " << inventory.get(i)->objectname << " ";
    cout << "\n********************************************\n";
}

void GameState::create_init_state(){
    for (int ri = 0; ri < 3; ++ri){
        Room* r = new Room;
        r->roomname = roomnames[ri];
        if (ri == 0){
            for (int i=0;i<7;++i){ Object* o=new Object; o->objectname = objectnames[cell_objects[i]]; r->room_objects.addBack(o); }
        } else if (ri == 1){
            for (int i=0;i<5;++i){ Object* o=new Object; o->objectname = objectnames[toilet_objects[i]]; r->room_objects.addBack(o); }
        } else {
            for (int i=0;i<2;++i){ Object* o=new Object; o->objectname = objectnames[out_objects[i]]; r->room_objects.addBack(o); }
        }
        rooms.addBack(r);
    }
}

// ------------------ Ýteratif DFS (Stack = DoublyList) ------------------
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    GameState start; 
    start.create_init_state();

    // Stack: tail’e push, tail’den pop
    DoublyList<NodeState*> st;

    NodeState* root = new NodeState;
    root->s = start;
    st.addBack(root);

    DoublyList<Signature*> visited;

    const long MAX_EXPANSIONS = 200000; // emniyet sýnýrý
    long expansions = 0;

    while (st.elemcount > 0){
        // pop
        NodeState* cur = st.tail->data;
        st.removeBack();

        // visited kontrol
        Signature sig = make_sig(cur->s);
        if (visited_contains(visited, sig)) { delete cur; continue; }
        visited_add(visited, sig);

        if (cur->s.win){
            cout << "Game won!\nWinning actions sequence (chronological):\n";
            int idx = 1;
            for (Node<Step*>* p = cur->path.head; p; p = p->next, ++idx){
                cout << idx << ") " << ACTION_NAME[p->data->action]
                     << " -> " << p->data->objectName
                     << " (Result=" << p->data->result << ")\n";
            }
            // Not: Kýsa koþu — bellek temizliði atlanabilir; süreç biter.
            return 0;
        }
        if (cur->s.lose){ delete cur; continue; }

        // Oda + Envanter toplamýnda dene
        int roomCount = cur->s.rooms.get(cur->s.room_id)->room_objects.elemcount;
        int invCount  = cur->s.inventory.elemcount;
        int totalObjs = roomCount + invCount;

        for (int action = 1; action <= 5; ++action){
            for (int obj = 0; obj < totalObjs; ++obj){
                GameState nxt = clone_state(cur->s);
                int result = nxt.advance(action, obj);
                if (result <= 0 || nxt.lose) continue;

                // Adým ismi — KAYIT *öncesi* durumdan okunur (daha anlamlý)
                string objName;
                if (obj < roomCount)
                    objName = cur->s.rooms.get(cur->s.room_id)->room_objects.get(obj)->objectname;
                else
                    objName = cur->s.inventory.get(obj - roomCount)->objectname;

                // Yeni düðüm
                NodeState* ns = new NodeState;
                ns->s = nxt;
                ns->path = clone_steps(cur->path);
                Step* stp = new Step; stp->action = action; stp->objectName = objName; stp->result = result;
                ns->path.addBack(stp);

                st.addBack(ns);

                if (++expansions > MAX_EXPANSIONS){
                    cout << "Search limit exceeded.\n";
                    return 0;
                }
            }
        }

        delete cur; // dallandýrýldý, iþimiz bitti
    }

    cout << "Game Over. Try again!\n";
    return 0;
}

