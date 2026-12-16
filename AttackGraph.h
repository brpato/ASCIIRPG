#ifndef ASCIIRPG_ATTACK_GRAPH_H
#define ASCIIRPG_ATTACK_GRAPH_H

#include <random>
#include <stdexcept>
#include <string>
#include <vector>

struct AttackMove {
    std::string name;
    int damage;
    bool requiresCharge = false;
};

// A weighted directed graph: node 0 is the decision node, and its
// outgoing edges point to the enemy's attack nodes.
class AttackGraph {
private:
    struct Edge {
        std::size_t destination;
        int chance;
    };

    struct Node {
        AttackMove move{"", 0, false};
        std::vector<Edge> edges;
    };

    std::vector<Node> nodes_{1};
    int totalChance_ = 0;

public:
    void addAttack(const AttackMove& move, int chance) {
        if (nodes_.size() > 3) {
            throw std::logic_error("An attack graph can have at most 3 attacks.");
        }
        if (move.name.empty() || move.damage < 0) {
            throw std::invalid_argument("Attack needs a name and nonnegative damage.");
        }
        if (chance <= 0 || totalChance_ + chance > 100) {
            throw std::invalid_argument("Attack chances must be positive and total at most 100.");
        }

        const std::size_t destination = nodes_.size();
        nodes_.push_back(Node{move, {}});
        nodes_[0].edges.push_back(Edge{destination, chance});
        totalChance_ += chance;
    }

    const AttackMove& chooseAttack() const {
        if (nodes_[0].edges.empty()) {
            throw std::logic_error("Cannot choose from an empty attack graph.");
        }
        if (totalChance_ != 100) {
            throw std::logic_error("Attack chances for an enemy must add up to 100.");
        }

        static thread_local std::mt19937 generator(std::random_device{}());
        std::uniform_int_distribution<int> roll(1, 100);
        const int result = roll(generator);

        int cumulativeChance = 0;
        for (const Edge& edge : nodes_[0].edges) {
            cumulativeChance += edge.chance;
            if (result <= cumulativeChance) {
                return nodes_[edge.destination].move;
            }
        }

        throw std::logic_error("Attack graph chance weights are invalid.");
    }
};

#endif
