#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <map>
#include <climits>
#include <cstdlib>
#include <ctime>

using namespace std;

struct Packet
{
  int id;
  string data;
  bool corrupted;
};

map<char, vector<pair<char, int>>> graph;

// Add edges to graph
void addEdge(char u, char v, int w)
{
  graph[u].push_back({v, w});
  graph[v].push_back({u, w});
}

// Dijkstra Shortest Path
vector<char> shortestPath(char src, char dest)
{
  map<char, int> dist;
  map<char, char> parent;

  for (auto node : graph)
  {
    dist[node.first] = INT_MAX;
  }

  priority_queue<pair<int, char>,
                 vector<pair<int, char>>,
                 greater<pair<int, char>>>
      pq;

  dist[src] = 0;
  pq.push({0, src});

  while (!pq.empty())
  {
    char current = pq.top().second;
    int currentDist = pq.top().first;
    pq.pop();

    for (auto neighbor : graph[current])
    {
      char next = neighbor.first;
      int weight = neighbor.second;

      if (currentDist + weight < dist[next])
      {
        dist[next] = currentDist + weight;
        parent[next] = current;
        pq.push({dist[next], next});
      }
    }
  }

  vector<char> path;

  char crawl = dest;
  while (crawl != src)
  {
    path.push_back(crawl);
    crawl = parent[crawl];
  }

  path.push_back(src);

  reverse(path.begin(), path.end());

  return path;
}

// Split message into packets
vector<Packet> createPackets(string msg)
{
  vector<Packet> packets;

  int packetSize = 10;
  int id = 1;

  for (int i = 0; i < msg.length(); i += packetSize)
  {
    Packet p;
    p.id = id++;
    p.data = msg.substr(i, packetSize);
    p.corrupted = false;

    packets.push_back(p);
  }

  return packets;
}

// Fake CRC check
bool crcCheck(Packet &p)
{
  return !p.corrupted;
}

int main()
{

  srand(time(0));

  // Build Network Graph
  addEdge('A', 'B', 4);
  addEdge('A', 'D', 1);
  addEdge('D', 'C', 2);
  addEdge('C', 'E', 1);
  addEdge('B', 'E', 5);

  char source, destination;
  string message;

  cout << "NETWORK FAILURE & RECOVERY SIMULATOR\n";

  cout << "Enter Source Node: ";
  cin >> source;

  cout << "Enter Destination Node: ";
  cin >> destination;

  cin.ignore();

  cout << "Enter Message: ";
  getline(cin, message);

  cout << "[OK] Nodes set: "
       << source << " -> "
       << destination << endl;

  vector<Packet> packets = createPackets(message);

  cout << "[SUCCESS] "
       << packets.size()
       << " packets generated.\n";

  cout << "--- Starting Transmission ---\n";

  vector<char> path = shortestPath(source, destination);

  cout << "Shortest Path:\n";

  for (int i = 0; i < path.size(); i++)
  {
    cout << path[i];

    if (i != path.size() - 1)
      cout << " -> ";
  }

  cout << endl;

  // Transmission Simulation
  for (int i = 0; i < packets.size(); i++)
  {

    cout << "[LOG] Sending Packet "
         << packets[i].id
         << ": \""
         << packets[i].data
         << "\"\n";

    // Random corruption simulation
    if (rand() % 3 == 0)
    {
      packets[i].corrupted = true;
    }

    if (crcCheck(packets[i]))
    {

      cout << "[ACK] Packet "
           << packets[i].id
           << " received correctly.\n";
    }
    else
    {

      cout << "[!] Packet "
           << packets[i].id
           << " CORRUPTED during transmission.\n";

      cout << "[!] CRC Check Failed.\n";

      cout << "Requesting Retransmission...\n";

      cout << "[LOG] Retransmitting Packet "
           << packets[i].id
           << "...\n";

      packets[i].corrupted = false;

      cout << "[ACK] Packet "
           << packets[i].id
           << " received correctly.\n";
    }
  }

  cout << "[SUCCESS] Message delivered successfully.\n";

  return 0;
}