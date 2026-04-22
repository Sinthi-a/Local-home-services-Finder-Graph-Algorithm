#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <string>
#include <iomanip>
using namespace std;
const int INF     = INT_MAX;
const int NUM_LOC = 10;

const string LOC_NAME[10] = {
    "Karwan Bajar","Badda","Aftab Nagar","Rampura",
    "Bashundhara","Banasree","Mirpur","Uttara",
    "Dhanmondi","Motijheel"
};

struct Provider {
    string name;
    string serviceType;
    int    location;
    int    pricePerHour;  // BDT
};

struct Result {
    Provider provider;
    int      distance;
    int      price;
};

typedef pair<int,int> Edge;  // {weight, node}

// ─────────────────────────────────────────────
//  GRAPH  (adjacency list, hardcoded)
// ─────────────────────────────────────────────
vector<Edge> g[10];

void buildGraph() {
    int edges[][3] = {
    {0,8,3},{0,3,4},{0,6,7},
    {1,3,2},{1,4,3},{1,2,2},
    {2,3,3},{2,5,2},
    {3,5,2},{3,9,5},
    {4,7,8},
    {6,7,9},{6,8,5},
  {8,9,4}
};
    int n = (int)(sizeof(edges)/sizeof(edges[0]));
    for (int i = 0; i < n; i++) {
        int a=edges[i][0], b=edges[i][1], w=edges[i][2];
        g[a].push_back(make_pair(w,b));
        g[b].push_back(make_pair(w,a));
    }
}

//  Service providers data

Provider allProviders[] = {
    // Plumbers
    {"Rahim Uddin",   "Plumber",       1, 300},
    {"Karim Mia",     "Plumber",       3, 250},
    {"Sumon Ali",     "Plumber",       6, 350},
    {"Jakir Hossain", "Plumber",       8, 280},
    {"Shopon Dey",    "Plumber",       5, 290},
    // Electricians
    {"Faruk Ahmed",   "Electrician",   2, 400},
    {"Razu Islam",    "Electrician",   5, 370},
    {"Babul Sarkar",  "Electrician",   7, 420},
    {"Milon Chandro", "Electrician",   9, 390},
    {"Aziz Mia",      "Electrician",   6, 400},
    // Carpenters
    {"Shafiq Mistry", "Carpenter",     1, 500},
    {"Delwar Hossen", "Carpenter",     4, 460},
    {"Nayan Das",     "Carpenter",     8, 480},
    {"Nayan Bhai",    "Carpenter",     7, 300},
    // Painters
    {"Rubel Paint",   "Painter",       2, 350},
    {"Liton Painter", "Painter",       6, 320},
    {"Masum Art",     "Painter",       9, 370},
    // AC Technicians
    {"CoolFix BD",    "AC Technician", 3, 600},
    {"Ice ac Svc",    "AC Technician", 7, 590},
    {"Shafiq ac",     "AC Technician", 7, 550},
    {"First Fix",     "AC Technician", 0, 580}
};
const int NUM_P = (int)(sizeof(allProviders)/sizeof(allProviders[0]));

// ─────────────────────────────────────────────
//  1. DIJKSTRA'S ALGORITHM
//     Fills dist[] with shortest distances from
//     source to every other node.
// ─────────────────────────────────────────────
void dijkstra(int source, int dist[]) {
    for (int i = 0; i < NUM_LOC; i++) dist[i] = INF;

    // min-heap: {distance, node}
    priority_queue<Edge, vector<Edge>, greater<Edge>> pq;
    dist[source] = 0;
    pq.push(make_pair(0, source));

    while (!pq.empty()) {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (d > dist[u]) continue;  // stale entry

        for (int i = 0; i < (int)g[u].size(); i++) {
            int w = g[u][i].first;
            int v = g[u][i].second;
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push(make_pair(dist[v], v));
            }
        }
    }
}

//  2. MERGE SORT
void mergeParts(vector<Result>& arr, int l, int m, int r) {
    vector<Result> left (arr.begin()+l,   arr.begin()+m+1);
    vector<Result> right(arr.begin()+m+1, arr.begin()+r+1);
    int i=0, j=0, k=l;
    while (i < (int)left.size() && j < (int)right.size())
        arr[k++] = (left[i].price <= right[j].price) ? left[i++] : right[j++];
    while (i < (int)left.size())  arr[k++] = left[i++];
    while (j < (int)right.size()) arr[k++] = right[j++];
}

void mergeSort(vector<Result>& arr, int l, int r) {
    if (l >= r) return;
    int m = (l+r)/2;
    mergeSort(arr, l, m);
    mergeSort(arr, m+1, r);
    mergeParts(arr, l, m, r);
}
//  3. GREEDY SELECTION
vector<Result> greedyPickTop3(vector<Result>& candidates) {
    mergeSort(candidates, 0, (int)candidates.size()-1);

    vector<Result> top;
    for (int i = 0; i < (int)candidates.size() && (int)top.size() < 3; i++)
        top.push_back(candidates[i]);
    return top;
}

void printHeader() {
    cout << "\n";
    cout << "          Local Home Services Finder  |  v1.0\n";
    cout << " _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ \n\n";
}

void printLocations() {
    cout << "  Available Locations:\n";
    for (int i = 0; i < NUM_LOC; i++)
        cout << "    [" << i << "] " << LOC_NAME[i] << "\n";
    cout << "\n";
}

void printServices() {
    cout << "  Service Types:\n";
    cout << "    [1] Plumber\n";
    cout << "    [2] Electrician\n";
    cout << "    [3] Carpenter\n";
    cout << "    [4] AC Technician\n\n";
}

void printDiv() {
    cout << " _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _\n";
}

void printResult(int rank, const Result& res) {
    string distStr  = to_string(res.distance) + " km";
    string priceStr = "BDT " + to_string(res.price);
    cout << "   _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _\n";
    cout << "    Recommendation *" << rank << "          \n";
    cout << "   _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ \n";
    cout << "     Name     : " << left << setw(28) << res.provider.name               << "\n";
    cout << "     Service  : " << left << setw(28) << res.provider.serviceType        << "\n";
    cout << "     Location : " << left << setw(28) << LOC_NAME[res.provider.location] << "\n";
    cout << "     Distance : " << left << setw(28) << distStr                         << "\n";
    cout << "     Price    : " << left << setw(28) << priceStr                        << "\n";
    cout << "  _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _\n\n";
}
int main() {
    buildGraph();
    printHeader();

    string svcNames[] = {
        "", "Plumber", "Electrician", "Carpenter", "AC Technician"
    };

    while (true) {

        // Location
        printLocations();
        int userLoc;
        cout << "  Enter your location number (0-9): ";
        cin >> userLoc;
        if (userLoc < 0 || userLoc >= NUM_LOC) {
            cout << "  [!] Invalid location. Try again.\n\n";
            continue;
        }
        cout << "  Location: " << LOC_NAME[userLoc] << "\n\n";

        // ── Step 2: Service type ────────────────────
        printServices();
        int svcChoice;
        cout << "  Enter service number (1-4): ";
        cin >> svcChoice;
        if (svcChoice < 1 || svcChoice > 4) {
            cout << "  [!] Invalid service. Try again.\n\n";
            continue;
        }
        string chosen = svcNames[svcChoice];
        cout << "  Service: " << chosen << "\n\n";

        // ── Step 3: Run Dijkstra ────────────────────
        int dist[10];
        dijkstra(userLoc, dist);

        // ── Step 4: Filter by service & reachability
        vector<Result> candidates;
        for (int i = 0; i < NUM_P; i++) {
            Provider& p = allProviders[i];
            if (p.serviceType == chosen && dist[p.location] != INF) {
                Result res;
                res.provider = p;
                res.distance = dist[p.location];
                res.price    = p.pricePerHour;
                candidates.push_back(res);
            }
        }

        if (candidates.empty()) {
            cout << "\n  [!] No " << chosen << " found near "
                 << LOC_NAME[userLoc] << ".\n\n";
            char again;
            cout << "  Search again? (y/n): ";
            cin >> again;
            if (again == 'n' || again == 'N') break;
            cout << "\n";
            continue;
        }

        // ── Step 5: Greedy top 3 by lowest price ───
        vector<Result> top3 = greedyPickTop3(candidates);

        // ── Step 6: Display ─────────────────────
        printDiv();
        cout << "  Top " << top3.size() << " " << chosen
             << "(s) near " << LOC_NAME[userLoc] << "\n";
        printDiv();
        cout << "\n";
        for (int i = 0; i < (int)top3.size(); i++)
            printResult(i+1, top3[i]);

        // ── Step 7: Again? ──────────────────────
        char again;
        cout << "  Search again? (y/n): ";
        cin >> again;
        if (again == 'n' || again == 'N') {
            cout << "\n  Thank you for using FixNear! Goodbye.\n\n";
            break;
        }
        cout << "\n";
    }
    return 0;
}
