#include <iostream>
#include <unordered_set>
#include <unordered_map>
#include <string>
#include <utility>
#include <random>

std::string GenRandomString() {
	std::string rand_str;
	rand_str.reserve(10);
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<> dis('a', 'z');

	for (int i = 0; i < 10; ++i) {
		rand_str += static_cast<char>(dis(gen));
	}
	return rand_str;
}

int GenRandomNumber(int max) {
	int rand_int = 0;
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<int> dis(0, max);

	rand_int = dis(gen);
	return rand_int;
}

enum Actitons {
	CREATE_AND_SUBSCRIBE,
	CREATE_EVENT,
	UNSUBSCRIBE,
	SUBSCRIBE,
	INACTION
};

class Node {
public:
	Node(std::string name) : name_(name){}

	void CreateAndSubscribe(Node* node) {
		node->Subscribe(this);
		node->participation_ = false;
	}
	void CreateEvent() {
		int event_data = GenRandomNumber(100);
		for (auto& sub : subs_) {
			sub->AddData(event_data, name_);
		}
	}

	void AddData(int data, std::string name_sender) {
		data_and_events_counter_[name_sender].first++;
		data_and_events_counter_[name_sender].second += data;
		if (event_handler_ == 0) {
			std::cout << name_sender << " -> " << name_ << ": S = " << data_and_events_counter_[name_sender].second << "\n";
		}
		else {
			std::cout << name_sender << " -> " << name_ << ": N = " << data_and_events_counter_[name_sender].first << "\n";
		}
	}

	void Unsubscribe() {
		if (neighbours_.size() != 0) {
			auto it = neighbours_.begin();
			std::advance(it, GenRandomNumber(neighbours_.size() - 1));
			Node* neighbour = *it;
			neighbours_.erase(it);
			neighbour->subs_.erase(this);
		}
	}
	void Subscribe(Node* node) {
		if (neighbours_.find(node) != neighbours_.end() || name_ != node->name_) {
			subs_.insert(node);
			node->neighbours_.insert(this);
			node->event_handler_ = GenRandomNumber(1);
		}
	}
	bool IsEmptyNeighbours() {
		return neighbours_.size() == 0;
	}
	bool GetPartipication() const {
		return participation_;
	}
	void SetPartipication() {
		 participation_ = true;
	}
private:
	std::string name_;
	std::unordered_set<Node*> subs_;
	std::unordered_set<Node*> neighbours_;
	bool participation_ = true;
	int event_handler_ = 0;
	std::unordered_map<std::string, std::pair<int, int>> data_and_events_counter_;
};

class Network {
public:
	void CreateNodes() noexcept {
		all_nodes_.reserve(count_nodes_create_);
		for (size_t i = 0; i < count_nodes_create_; i++) {
			Node* node = new Node(GenRandomString());
			all_nodes_.insert(node);
		}
		StartSubscribing();
	}

	void SimulationStrat() {
		while (true) {
			std::vector<Node*> copy;
			copy.reserve(all_nodes_.size());
			for (auto& node : all_nodes_) {
				copy.push_back(node);
			}
			for (size_t i = 0; i < copy.size(); i++) {
				switch (GenRandomNumber(4)) {
				case CREATE_AND_SUBSCRIBE: {

					Node* node = new Node(GenRandomString());
					all_nodes_.insert(node);
					copy[i]->CreateAndSubscribe(node);
					break;
					}
				case CREATE_EVENT: {
					copy[i]->CreateEvent();
					break;
					}
				case UNSUBSCRIBE: {
					copy[i]->Unsubscribe();
					break;
					}
				case SUBSCRIBE: {
					size_t random_index = GenRandomNumber(copy.size() - 1);
					copy[i]->Subscribe(copy[random_index]);
					break;
					}
				case INACTION: {
					break;
					}
				default: {
					break;
					}
				}
			}
			std::vector<Node*> nodes_to_remove;
			for (auto& node : all_nodes_) {
				if (node->GetPartipication() == true && node->IsEmptyNeighbours()) {
					nodes_to_remove.push_back(node);
				}
				if (node->GetPartipication() == false) {
					node->SetPartipication();
				}
			}
			for (auto node : nodes_to_remove) {
				all_nodes_.erase(node);
				delete node;
			}
		}
	}

	void StartSubscribing() {
		if (all_nodes_.empty()) {
			return;
		}
		std::vector<Node*> copy;
		copy.reserve(all_nodes_.size());
		for (auto& node : all_nodes_) {
			copy.push_back(node);
		}
		for (size_t i = 0; i < copy.size(); i++) {
			int random_index = GenRandomNumber(copy.size() - 1);
			copy[i]->Subscribe(copy[random_index]);
		}
	}

	~Network() {
		for (auto node : all_nodes_) {
			delete node;
		}
		all_nodes_.clear();
	}
private:
	size_t count_nodes_create_ = 10;
	std::unordered_set<Node*> all_nodes_;
};

int main()
{
	Network network;
	network.CreateNodes();
	network.SimulationStrat();
}
