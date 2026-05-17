#ifndef STORAGE_H
#define STORAGE_H

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

static void _write_trains_r(ofstream& out, Node* node) {
    if (node == nullptr) return;
    _write_trains_r(out, node->left);
    out << "id=" << node->data.id
        << "|name=" << node->data.name
        << "|coach_count=" << node->data.coach_count << endl;
    _write_trains_r(out, node->right);
}

static string _parse_val(const string& token) {
    size_t eq = token.find('=');
    if (eq == string::npos) return "";
    return token.substr(eq + 1);
}

static int _split(const string& line, char delim, string parts[], int maxParts) {
    int count = 0;
    string cur;
    for (size_t i = 0; i <= line.size(); i++) {
        if (i == line.size() || line[i] == delim) {
            if (count < maxParts) parts[count++] = cur;
            cur = "";
        }
        else {
            cur += line[i];
        }
    }
    return count;
}

inline bool save_trains(Node* avlRoot, const string& filename = "railway_trains.txt") {
    ofstream out(filename.c_str());
    if (!out.is_open()) {
        cout << "[Storage] ERROR: Cannot open \"" << filename << "\" for writing." << endl;
        return false;
    }
    out << "[TRAINS]" << endl;
    _write_trains_r(out, avlRoot);
    out << "[END_TRAINS]" << endl;
    out.close();
    cout << "[Storage] Trains saved to \"" << filename << "\"." << endl;
    return true;
}

inline bool load_trains(Node*& avlRoot, const string& filename = "railway_trains.txt") {
    ifstream in(filename.c_str());
    if (!in.is_open()) {
        cout << "[Storage] ERROR: Cannot open \"" << filename << "\" for reading." << endl;
        return false;
    }
    while (avlRoot != nullptr) avlRoot = del_train(avlRoot, avlRoot->data.id);

    string line;
    bool inside = false;
    int loaded = 0;
    while (getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line == "[TRAINS]") { inside = true;  continue; }
        if (line == "[END_TRAINS]") { inside = false; continue; }
        if (!inside || line.empty()) continue;

        string parts[3];
        int n = _split(line, '|', parts, 3);
        if (n < 3) continue;
        int    id = stoi(_parse_val(parts[0]));
        string name = _parse_val(parts[1]);
        int    coaches = stoi(_parse_val(parts[2]));
        avlRoot = insert_train(avlRoot, id, name, coaches);
        loaded++;
    }
    in.close();
    cout << "[Storage] " << loaded << " train(s) loaded from \"" << filename << "\"." << endl;
    return true;
}


inline bool save_coaches(Coaches trainCoaches[], int maxTrains,
    const string& filename = "railway_coaches.txt") {
    ofstream out(filename.c_str());
    if (!out.is_open()) {
        cout << "[Storage] ERROR: Cannot open \"" << filename << "\" for writing." << endl;
        return false;
    }
    out << "[COACHES]" << endl;
    for (int tid = 1; tid <= maxTrains; tid++) {
        if (trainCoaches[tid].head == nullptr) continue;
        out << "train=" << tid << "|coaches=";
        Coach* c = trainCoaches[tid].head;
        while (c != nullptr) {
            out << c->coach_id;
            if (c->next != nullptr) out << ",";
            c = c->next;
        }
        out << endl;
    }
    out << "[END_COACHES]" << endl;
    out.close();
    cout << "[Storage] Coaches saved to \"" << filename << "\"." << endl;
    return true;
}

inline bool load_coaches(Coaches trainCoaches[], int maxTrains,
    const string& filename = "railway_coaches.txt") {
    ifstream in(filename.c_str());
    if (!in.is_open()) {
        cout << "[Storage] ERROR: Cannot open \"" << filename << "\" for reading." << endl;
        return false;
    }
    for (int i = 0; i <= maxTrains; i++) {
        Coach* c = trainCoaches[i].head;
        while (c != nullptr) { Coach* nx = c->next; delete c; c = nx; }
        trainCoaches[i].head = nullptr;
        trainCoaches[i].tail = nullptr;
    }
    string line;
    bool inside = false;
    int loaded = 0;
    while (getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line == "[COACHES]") { inside = true;  continue; }
        if (line == "[END_COACHES]") { inside = false; continue; }
        if (!inside || line.empty()) continue;

        string parts[2];
        _split(line, '|', parts, 2);
        int tid = stoi(_parse_val(parts[0]));
        if (tid < 0 || tid > maxTrains) continue;
        string coachList = _parse_val(parts[1]);
        string cids[200];
        int cnt = _split(coachList, ',', cids, 200);
        for (int i = 0; i < cnt; i++) {
            if (!cids[i].empty()) {
                trainCoaches[tid].insert_at_end(stoi(cids[i]));
                loaded++;
            }
        }
    }
    in.close();
    cout << "[Storage] " << loaded << " coach record(s) loaded from \"" << filename << "\"." << endl;
    return true;
}

inline bool save_network(RailwayNetwork& net, const string& filename = "railway_network.txt") {
    ofstream out(filename.c_str());
    if (!out.is_open()) {
        cout << "[Storage] ERROR: Cannot open \"" << filename << "\" for writing." << endl;
        return false;
    }
    out << "[NETWORK]" << endl;
    for (int i = 0; i < RailwayNetwork::size; i++) {
        Route* r = net.routes[i];
        while (r != nullptr) {
            if (i < r->des_index)
                out << i << "," << r->des_index << "," << r->distance << endl;
            r = r->next;
        }
    }
    out << "[END_NETWORK]" << endl;
    out.close();
    cout << "[Storage] Network saved to \"" << filename << "\"." << endl;
    return true;
}

inline bool load_network(RailwayNetwork& net, const string& filename = "railway_network.txt") {
    ifstream in(filename.c_str());
    if (!in.is_open()) {
        cout << "[Storage] ERROR: Cannot open \"" << filename << "\" for reading." << endl;
        return false;
    }
    for (int i = 0; i < RailwayNetwork::size; i++) {
        Route* r = net.routes[i];
        while (r != nullptr) { Route* nx = r->next; delete r; r = nx; }
        net.routes[i] = nullptr;
    }
    string line;
    bool inside = false;
    int loaded = 0;
    while (getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line == "[NETWORK]") { inside = true;  continue; }
        if (line == "[END_NETWORK]") { inside = false; continue; }
        if (!inside || line.empty()) continue;

        string parts[3];
        _split(line, ',', parts, 3);
        net.add_route(stoi(parts[0]), stoi(parts[1]), stod(parts[2]));
        loaded++;
    }
    in.close();
    cout << "[Storage] " << loaded << " route(s) loaded from \"" << filename << "\"." << endl;
    return true;
}

inline bool save_seats(Seating trainSeats[], int maxTrains,
    const string& filename = "railway_seats.txt") {
    ofstream out(filename.c_str());
    if (!out.is_open()) {
        cout << "[Storage] ERROR: Cannot open \"" << filename << "\" for writing." << endl;
        return false;
    }
    out << "[SEATS]" << endl;
    for (int tid = 1; tid <= maxTrains; tid++) {
        for (int i = 0; i < Seating::size; i++) {
            Seat* s = trainSeats[tid].seats[i];
            while (s != nullptr) {
                out << "train=" << tid
                    << "|seat=" << s->seat_no
                    << "|booked=" << (s->booked ? 1 : 0) << endl;
                s = s->next;
            }
        }
    }
    out << "[END_SEATS]" << endl;
    out.close();
    cout << "[Storage] Seats saved to \"" << filename << "\"." << endl;
    return true;
}

inline bool load_seats(Seating trainSeats[], int maxTrains,
    const string& filename = "railway_seats.txt") {
    ifstream in(filename.c_str());
    if (!in.is_open()) {
        cout << "[Storage] ERROR: Cannot open \"" << filename << "\" for reading." << endl;
        return false;
    }
    for (int tid = 0; tid <= maxTrains; tid++) {
        trainSeats[tid].delete_seats();
        trainSeats[tid].delete_BST(trainSeats[tid].root);
        trainSeats[tid].root = nullptr;
    }
    string line;
    bool inside = false;
    int loaded = 0;
    while (getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line == "[SEATS]") { inside = true;  continue; }
        if (line == "[END_SEATS]") { inside = false; continue; }
        if (!inside || line.empty()) continue;

        string parts[3];
        _split(line, '|', parts, 3);
        int  tid = stoi(_parse_val(parts[0]));
        int  seatNo = stoi(_parse_val(parts[1]));
        bool booked = (_parse_val(parts[2]) == "1");
        if (tid >= 0 && tid <= maxTrains)
            trainSeats[tid].add_seat(seatNo, booked);
        loaded++;
    }
    in.close();
    cout << "[Storage] " << loaded << " seat record(s) loaded from \"" << filename << "\"." << endl;
    return true;
}


inline bool save_all(Node* avlRoot, Coaches trainCoaches[], RailwayNetwork& net,
    Seating trainSeats[], int maxTrains,
    const string& filename = "railway_data.txt") {
    ofstream out(filename.c_str());
    if (!out.is_open()) {
        cout << "[Storage] ERROR: Cannot open \"" << filename << "\" for writing." << endl;
        return false;
    }

    out << "[TRAINS]" << endl;
    _write_trains_r(out, avlRoot);
    out << "[END_TRAINS]" << endl << endl;

    out << "[COACHES]" << endl;
    for (int tid = 1; tid <= maxTrains; tid++) {
        if (trainCoaches[tid].head == nullptr) continue;
        out << "train=" << tid << "|coaches=";
        Coach* c = trainCoaches[tid].head;
        while (c != nullptr) {
            out << c->coach_id;
            if (c->next != nullptr) out << ",";
            c = c->next;
        }
        out << endl;
    }
    out << "[END_COACHES]" << endl << endl;

    out << "[NETWORK]" << endl;
    for (int i = 0; i < RailwayNetwork::size; i++) {
        Route* r = net.routes[i];
        while (r != nullptr) {
            if (i < r->des_index)
                out << i << "," << r->des_index << "," << r->distance << endl;
            r = r->next;
        }
    }
    out << "[END_NETWORK]" << endl << endl;

    out << "[SEATS]" << endl;
    for (int tid = 1; tid <= maxTrains; tid++) {
        for (int i = 0; i < Seating::size; i++) {
            Seat* s = trainSeats[tid].seats[i];
            while (s != nullptr) {
                out << "train=" << tid
                    << "|seat=" << s->seat_no
                    << "|booked=" << (s->booked ? 1 : 0) << endl;
                s = s->next;
            }
        }
    }
    out << "[END_SEATS]" << endl;

    out.close();
    cout << "[Storage] All data saved to \"" << filename << "\"." << endl;
    return true;
}

inline bool load_all(Node*& avlRoot, Coaches trainCoaches[], RailwayNetwork& net,
    Seating trainSeats[], int maxTrains,
    const string& filename = "railway_data.txt") {
    ifstream in(filename.c_str());
    if (!in.is_open()) {
        cout << "[Storage] ERROR: Cannot open \"" << filename << "\" for reading." << endl;
        return false;
    }

    while (avlRoot != nullptr) avlRoot = del_train(avlRoot, avlRoot->data.id);
    for (int i = 0; i <= maxTrains; i++) {
        Coach* c = trainCoaches[i].head;
        while (c != nullptr) { Coach* nx = c->next; delete c; c = nx; }
        trainCoaches[i].head = nullptr;
        trainCoaches[i].tail = nullptr;
    }
    for (int i = 0; i < RailwayNetwork::size; i++) {
        Route* r = net.routes[i];
        while (r != nullptr) { Route* nx = r->next; delete r; r = nx; }
        net.routes[i] = nullptr;
    }
    for (int tid = 0; tid <= maxTrains; tid++) {
        trainSeats[tid].delete_seats();
        trainSeats[tid].delete_BST(trainSeats[tid].root);
        trainSeats[tid].root = nullptr;
    }

    string line;
    bool inTrains = false, inCoaches = false, inNetwork = false, inSeats = false;
    int t_loaded = 0, c_loaded = 0, r_loaded = 0, s_loaded = 0;

    while (getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();

        if (line == "[TRAINS]") { inTrains = true;  continue; }
        else if (line == "[END_TRAINS]") { inTrains = false; continue; }
        else if (line == "[COACHES]") { inCoaches = true;  continue; }
        else if (line == "[END_COACHES]") { inCoaches = false; continue; }
        else if (line == "[NETWORK]") { inNetwork = true;  continue; }
        else if (line == "[END_NETWORK]") { inNetwork = false; continue; }
        else if (line == "[SEATS]") { inSeats = true;  continue; }
        else if (line == "[END_SEATS]") { inSeats = false; continue; }

        if (line.empty()) continue;

        if (inTrains) {
            string parts[3];
            int n = _split(line, '|', parts, 3);
            if (n < 3) continue;
            avlRoot = insert_train(avlRoot,
                stoi(_parse_val(parts[0])),
                _parse_val(parts[1]),
                stoi(_parse_val(parts[2])));
            t_loaded++;
        }
        else if (inCoaches) {
            string parts[2];
            _split(line, '|', parts, 2);
            int tid = stoi(_parse_val(parts[0]));
            if (tid < 0 || tid > maxTrains) continue;
            string coachList = _parse_val(parts[1]);
            string cids[200];
            int cnt = _split(coachList, ',', cids, 200);
            for (int i = 0; i < cnt; i++) {
                if (!cids[i].empty()) {
                    trainCoaches[tid].insert_at_end(stoi(cids[i]));
                    c_loaded++;
                }
            }
        }
        else if (inNetwork) {
            string parts[3];
            _split(line, ',', parts, 3);
            net.add_route(stoi(parts[0]), stoi(parts[1]), stod(parts[2]));
            r_loaded++;
        }
        else if (inSeats) {
            string parts[3];
            _split(line, '|', parts, 3);
            int  tid = stoi(_parse_val(parts[0]));
            int  seatNo = stoi(_parse_val(parts[1]));
            bool booked = (_parse_val(parts[2]) == "1");
            if (tid >= 0 && tid <= maxTrains)
                trainSeats[tid].add_seat(seatNo, booked);
            s_loaded++;
        }
    }

    in.close();
    cout << "[Storage] Loaded from \"" << filename << "\": "
        << t_loaded << " train(s), "
        << c_loaded << " coach(es), "
        << r_loaded << " route(s), "
        << s_loaded << " seat(s)." << endl;
    return true;
}

#endif