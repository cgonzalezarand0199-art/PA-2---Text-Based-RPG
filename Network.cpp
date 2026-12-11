#include "Network.h"
#include <iostream>

// ===================== GIVEN HELPERS (do not change) =====================

// Reads the next line that is not blank.
// Spaces at the start of the line are removed.
// Returns false when the file has no more lines.
bool Network::nextLine(std::ifstream& in, std::string& line) {
    std::string raw;
    while (std::getline(in, raw)) {
        int start = 0;
        while (start < (int)raw.size() && (raw[start] == ' ' || raw[start] == '\t')) {
            start++;
        }
        line = raw.substr(start);
        // Files saved on Windows can end each line with an extra '\r'.
        if (!line.empty() && line[line.size() - 1] == '\r') {
            line = line.substr(0, line.size() - 1);
        }
        if (!line.empty()) {
            return true;
        }
    }
    return false;
}

// Splits a line at its first space.
// splitFirst("FRIENDS Ava Ben", first, rest) gives first = "FRIENDS", rest = "Ava Ben".
// If there is no space, rest is "".
void Network::splitFirst(const std::string& line, std::string& first, std::string& rest) const {
    int space = (int)line.find(' ');
    if (space < 0) {
        first = line;
        rest = "";
        return;
    }
    first = line.substr(0, space);
    rest = line.substr(space + 1);
}

// The vertex number for name, or -1 if name is not in the network.
// Uses count and at, not [], because [] would ADD name if it is missing.
int Network::indexOf(const std::string& name) const {
    if (index_.count(name) == 0) {
        return -1;
    }
    return index_.at(name);
}

// ===================== SETUP =====================

// TODO 6: make people_ an array of MAX_PEOPLE pointers, all nullptr.
// graph_ needs room for MAX_PEOPLE vertices.
Network::Network() : people_(nullptr), graph_(MAX_PEOPLE) {
    people_ = new Person*[MAX_PEOPLE];
    for (int i = 0; i < MAX_PEOPLE; i++) {
        people_[i] = nullptr;
    }
}

// TODO 7: free every Person and the people_ array.
// (graph_ and index_ clean up after themselves.)
Network::~Network() {
    if (people_ != nullptr) {
        for (int i = 0; i < MAX_PEOPLE; i++) {
            delete people_[i];
        }
        delete[] people_;
    }
}

// TODO 8: open the network file and build the network.
//   The file has two kinds of lines:
//     PERSON <name> <bio>     name is one word. bio is the rest of the line.
//     FRIENDS <name> <name>
//   - If the file will not open, print exactly:
//       Error: could not open file <fileName>
//   - For PERSON: if the name is already in the network, print exactly:
//       Error: <name> is listed twice.
//     Otherwise add a vertex, make the Person, and store name -> vertex in index_.
//   - For FRIENDS: if either name is not in the network, print exactly:
//       Error: <name> is not in the network.
//     If the friendship is to yourself or is listed twice, print exactly:
//       Error: bad friendship <name> <name>.
//   - Any other line: print exactly:
//       Error: unknown line: <line>
//   - Return false right after printing any error. Return true at the end.
bool Network::load(const std::string& fileName) {
    std::ifstream inFile(fileName);
    if (!inFile.is_open()) {
        std::cout << "Error: could not open file " << fileName << "\n";
        return false;
    }
    std::string line;
    while (nextLine(inFile, line)) {
        std::string keyword, rest;
        splitFirst(line, keyword, rest);
        if (keyword == "PERSON") {
            std::string name, bio;
            splitFirst(rest, name, bio);
            if (name.empty()) {
                std::cout << "Error: unknown line: " << line << "\n";
                return false;
            }
            if (indexOf(name) != -1) {
                std::cout << "Error: " << name << " is listed twice.\n";
                return false;
            }
            int v = graph_.addVertex();
            people_[v] = new Person(name, bio);
            index_.emplace(name, v);
        }
        else if (keyword == "FRIENDS") {
            std::string name1, name2;
            splitFirst(rest, name1, name2);
            if (name1.empty() || name2.empty()) {
                std::cout << "Error: unknown line: " << line << "\n";
                return false;
            }
            int u = indexOf(name1);
            if (u == -1) {
                std::cout << "Error: " << name1 << " is not in the network.\n";
                return false;
            }
            int v = indexOf(name2);
            if (v == -1) {
                std::cout << "Error: " << name2 << " is not in the network.\n";
                return false;
            }
            if (u == v || graph_.hasEdge(u, v)) {
                std::cout << "Error: bad friendship " <<name1 << " " << name2 << "\n";
                return false;
            }
            graph_.addEdge(u, v);
        }
        else {
            std::cout << "Error: unknown line: " << line << "\n";
            return false;
        }
    }
    return true;
}

// ===================== SEARCHING =====================

// TODO 9: breadth-first search from start.
//   When it finishes:
//     dist[v]   is the fewest friendships from start to v, or -1 if v cannot be reached.
//     parent[v] is the vertex BFS came from to reach v, or -1 for start and unreached vertices.
//   - Use Queue<int>. enqueue(new int(v)). Every pointer you dequeue, you delete.
//   - Visit neighbors in the order neighbors() gives them.
void Network::bfs(int start, int* parent, int* dist) const {
    int n = graph_.numVertices();
    for (int i = 0; i < n; i++) {
        parent[i] = -1;
        dist[i] = -1;
    }
    Queue<int> q;
    dist[start] = 0;
    q.enqueue(new int(start));

    while (!q.isEmpty()) {
        int* currPtr = q.dequeue();
        int u = *currPtr;
        delete currPtr;

        for (Node<int>* curr = graph_.neighbors(u); curr != nullptr; curr = curr->next) {
            int v = *(curr ->data);
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                parent[v] = u;
                q.enqueue(new int(v));
            }
        }
    }
}

// TODO 10: print how a and b are connected.
//   - If a name is not in the network, print exactly (check a first):
//       Error: <name> is not in the network.
//   - If a and b are the same person, print exactly:
//       That is the same person.
//   - If there is no path, print exactly:
//       <a> and <b> are not connected.
//   - Otherwise print exactly two lines:
//       Degrees of separation: <d>
//       Path: <a> -> <name> -> ... -> <b>
//   Hint: parent[] walks the path BACKWARD, from b to a.
void Network::degreesOfSeparation(const std::string& a, const std::string& b) const {
    int u = indexOf(a);
    if (u == -1) {
        std::cout << "Error: " << a << " is not in the network.\n";
        return;
    }
    int v = indexOf(b);
    if (v == -1) {
        std::cout << "Error: " << b << " is not in the network.\n";
        return;
    }
    if (u == v) {
        std::cout << "That is the same person." << std::endl;
        return;
    }

    int n = graph_.numVertices();
    int* parent = new int[n];
    int* dist = new int[n];
    bfs(u, parent, dist);

    if (dist[v] == -1) {
        std::cout  << a << " and " << b << " are not connected.\n";
    } else {
        std::cout << "Degrees of separation: " << dist[v] << "\n";

        int* path = new int[dist[v] + 1];
        int count = 0;
        for (int curr = v; curr != -1; curr = parent[curr]) {
            path[count++] = curr;
        }
        std::cout << "Path: ";
        for (int i = count - 1; i >= 0; --i) {
            std::cout << people_[path[i]]->getName();
            if (i > 0) std::cout << " -> ";
        }
        std::cout << "\n";
        delete [] path;
    }
    delete [] parent;
    delete [] dist;
}

// TODO 11: suggest new friends for name: friends of friends who are not
// already friends with name, and are not name.
//   - If name is not in the network, print exactly:
//       Error: <name> is not in the network.
//   - Otherwise print:
//       Friend suggestions for <name>:
//     then one line per suggestion, in vertex order (the order people appear in the file):
//         <suggestion> (<k> mutual)
//     where k is how many friends they share with name.
//     If there are none, print:
//         (none)
void Network::suggestFriends(const std::string& name) const {
    int u = indexOf(name);
    if (u == -1) {
        std::cout << "Error: " << name << " is not in the network.\n";
        return;
    }
    int n = graph_.numVertices();
    int* mutualCount = new int[n]();
    for (Node<int>* fNode = graph_.neighbors(u); fNode != nullptr; fNode = fNode->next) {
        int f = *(fNode->data);
        for (Node<int>* fofNode = graph_.neighbors(f); fofNode != nullptr; fofNode = fofNode->next) {
            int fof = *(fofNode->data);
            if (fof != u && !graph_.hasEdge(u, fof)) {
                mutualCount[fof]++;
            }
        }
    }
    std::cout << "Friend suggestions for " << name << ":\n";
    bool found = false;
    for (int i = 0; i < n; ++i) {
        if (mutualCount[i] > 0) {
            std::cout << "  " << people_[i]->getName() << " (" << mutualCount[i] << " mutual)\n";
            found = true;
        }
    }
    if (!found) {
        std::cout << "  (none)\n";
    }
    delete [] mutualCount;
}

// ===================== GROUPS =====================

// TODO 12: depth-first search. Give v and everyone reachable from v the same groupNumber.
//   - Must be recursive.
//   - group[w] is 0 if w has not been given a group yet.
void Network::markGroup(int v, int* group, int groupNumber) const {
    group[v] = groupNumber;
    for (Node<int>* curr = graph_.neighbors(v); curr != nullptr; curr = curr->next) {
        int w = *(curr->data);
        if (group[w]==0) {
            markGroup(w, group, groupNumber);
        }
    }
}

// TODO 13: print every friend group.
//   - Groups are numbered 1, 2, 3, ... Start a new group at the first person,
//     in vertex order, who does not have a group yet.
//   - Print exactly:
//       Friend groups: <count>
//     then one line per group:
//       Group <g> (<size>): <name>, <name>, ...
//     with names in vertex order.
void Network::friendGroups() const {
    int n = graph_.numVertices();
    int* group = new int[n]();
    int numGroups = 0;
    for (int i = 0; i < n; ++i) {
        if (group[i] == 0) {
            numGroups++;
            markGroup(i, group, numGroups);
        }
    }
    std::cout << "Friend groups: " << numGroups << "\n";
    for (int g = 1 ; g <= numGroups; ++g) {
        int size = 0;
        for (int i = 0; i < n; ++i) {
            if (group[i] == g) size++;
        }
        std::cout << "Group " << g << " (" << size << "): ";
        bool first = true;
        for (int i = 0; i < n; ++i) {
            if (group[i] == g) {
                if (!first) std::cout << ", ";
                std:: cout << people_[i]->getName();
                first = false;
            }
        }
        std::cout << "\n";
    }
    delete [] group;
}

// ===================== STATS =====================

// GIVEN. Uses your Graph.
void Network::printStats() const {
    int n = graph_.numVertices();
    std::cout << "People: " << n << std::endl;
    std::cout << "Friendships: " << graph_.numEdges() << std::endl;
    int best = -1;
    for (int v = 0; v < n; v++) {
        if (best == -1 || graph_.degree(v) > graph_.degree(best)) {
            best = v;
        }
    }
    if (best != -1) {
        std::cout << "Most friends: " << *people_[best] << " with " << graph_.degree(best) << std::endl;
    }
    std::cout << "Names in index: " << index_.size() << std::endl;
}

// EXTRA CREDIT. Replace the line below. See the assignment PDF, Section 9.
void Network::hashReport() const {
    std::cout << "Extra credit not done." << std::endl;
}
