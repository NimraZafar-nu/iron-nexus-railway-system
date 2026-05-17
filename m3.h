#include<iostream>
#include<string>
using namespace std;

struct Route {
	int des_index;
	double distance;
	Route* next;

	Route(int i, double d) {
		des_index = i;
		distance = d;
		next = nullptr;
	}
};

class RailwayNetwork {
public:
	static const int size = 15;
	Route* routes[size];
	string cities[size];

	RailwayNetwork() {
		for (int i = 0; i < size; i++) {
			routes[i] = nullptr;
			cities[i] = "";
		}
	}

	void add_city(int i, string name) {
		if (i >= 0 && i < size) {
			cities[i] = name;
		}
	}

	void add_route(int start, int end, double dis) {
		if (start < 0 || start >= size || end < 0 || end >= size) {
			cout << "Invalid indexes" << endl;
			return;
		}

		// start -> end
		Route* r1 = new Route(end, dis);
		r1->next = routes[start];
		routes[start] = r1;

		// end -> start
		Route* r2 = new Route(start, dis);
		r2->next = routes[end];
		routes[end] = r2;
	}

	void remove_route(int start, int end) {

		// remove start -> end
		Route* curr = routes[start];
		Route* prev = nullptr;

		while (curr != nullptr) {
			if (curr->des_index == end) {
				if (prev == nullptr) {
					routes[start] = curr->next;
				}
				else {
					prev->next = curr->next;
				}

				delete curr;
				break;
			}
			prev = curr;
			curr = curr->next;
		}

		// remove end -> start
		curr = routes[end];
		prev = nullptr;

		while (curr != nullptr) {
			if (curr->des_index == start) {
				if (prev == nullptr) {
					routes[end] = curr->next;
				}
				else {
					prev->next = curr->next;
				}

				delete curr;
				break;
			}
			prev = curr;
			curr = curr->next;
		}
	}

	void shortest_path(int start, int end) {

		double distances[size];
		bool visited[size];
		int path[size];

		for (int i = 0; i < size; i++) {
			distances[i] = 9999999;
			visited[i] = false;
			path[i] = -1;
		}

		distances[start] = 0;

		for (int i = 0; i < size; i++) {

			double min = 9999999;
			int t = -1;

			for (int j = 0; j < size; j++) {
				if (!visited[j] && distances[j] < min) {
					min = distances[j];
					t = j;
				}
			}

			if (t == -1) {
				break;
			}

			visited[t] = true;

			Route* route = routes[t];

			while (route != nullptr) {
				int u = route->des_index;
				double v = route->distance;

				if (!visited[u] && distances[t] + v < distances[u]) {
					distances[u] = distances[t] + v;
					path[u] = t;
				}

				route = route->next;
			}
		}

		if (distances[end] == 9999999) {
			cout << "No path from " << cities[start] << " to " << cities[end] << endl;
			return;
		}

		int temp[size];
		int count = 0;

		int curr = end;
		while (curr != -1) {
			temp[count++] = curr;
			curr = path[curr];
		}

		cout << "Shortest distance: " << distances[end] << endl;
		cout << "Path: ";

		for (int i = count - 1; i >= 0; i--) {
			cout << cities[temp[i]];
			if (i != 0) {
				cout << " -> ";
			}
		}
		cout << endl;
	}

	void display_network() {
		for (int i = 0; i < size; i++) {
			if (cities[i] != "") {
				cout << cities[i] << " -> ";

				Route* route = routes[i];
				while (route != nullptr) {
					cout << "(" << cities[route->des_index] << ", " << route->distance << ") ";
					route = route->next;
				}
				cout << endl;
			}
		}
	}
};

