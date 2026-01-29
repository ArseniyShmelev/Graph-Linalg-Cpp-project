#pragma once

#include <unordered_map>
#include <cstddef>
#include <utility>
#include <stdexcept>

namespace graph {

    template<typename Key, typename Value, typename Weight>

    class Graph {
    public:
        using key_type = Key;
        using value_type = Value;
        using weight_type = Weight;

        class Node {
        public:
            using edges_map = std::unordered_map<key_type, weight_type>;
            using iterator = typename edges_map::iterator;
            using const_iterator = typename edges_map::const_iterator;

            Node() = default;
            explicit Node(const value_type& v) : value_(v) {}
            explicit Node(value_type&& v) : value_(std::move(v)) {}
            Node(const Node&) = default;
            Node(Node&&) = default;
            Node& operator=(const Node&) = default;
            Node& operator=(Node&&) = default;

            bool empty() const noexcept { return edges_.empty(); }
            size_t size() const noexcept { return edges_.size(); }
            value_type& value() noexcept { return value_; }
            const value_type& value() const noexcept { return value_; }

            void clear() noexcept { edges_.clear(); }

            iterator begin() noexcept { return edges_.begin(); }
            const_iterator begin() const noexcept { return edges_.begin(); }
            const_iterator cbegin() const noexcept { return edges_.cbegin(); }
            iterator end() noexcept { return edges_.end(); }
            const_iterator end() const noexcept { return edges_.end(); }
            const_iterator cend() const noexcept { return edges_.cend(); }

        private:
            value_type value_{};
            edges_map edges_{};

            template<typename K, typename V, typename W>
            friend class Graph;
        };


        using nodes_map = std::unordered_map<key_type, Node>;
        using iterator = typename nodes_map::iterator;
        using const_iterator = typename nodes_map::const_iterator;

        Graph() = default;
        Graph (const Graph&) = default;
        Graph(Graph&&) noexcept = default;
        Graph& operator=(const Graph&) = default;
        Graph& operator=(Graph&&) noexcept = default;

        bool empty() const noexcept { return nodes_.empty(); }
        size_t size() const noexcept {return nodes_.size(); }
        void clear() noexcept { nodes_.clear(); }
        void swap(Graph& g_other) noexcept { nodes_.swap(g_other.nodes_); }

        iterator begin() noexcept { return nodes_.begin(); }
        const_iterator begin() const noexcept { return nodes_.begin(); }
        const_iterator cbegin() const noexcept { return nodes_.cbegin(); }
        iterator end() noexcept { return nodes_.end(); }
        const_iterator end() const noexcept { return nodes_.end(); }
        const_iterator cend() const noexcept { return nodes_.cend(); }

        value_type& operator[](const key_type& key) { return nodes_[key].value_; }

        value_type& at (const key_type& k)
        {
            auto it = nodes_.find(k);
            if (it == nodes_.end())
            {
                throw std::runtime_error("key not found");
            }

            return it->second.value_;
        }

        const value_type& at (const key_type& k) const
        {
            auto it = nodes_.find(k);
            if (it == nodes_.end())
            {
                throw std::runtime_error("key not found");
            }

            return it->second.value_;
        }

        iterator find(const key_type& k) noexcept { return nodes_.find(k); }
        const_iterator find(const key_type& k) const noexcept { return nodes_.find(k); }

        size_t degree_in(const key_type& k) const 
        {
            if (nodes_.find(k) == nodes_.end())
            {
                throw std::runtime_error("key not found");
            }

            size_t deg = 0;
            for(const auto& [key, node] : nodes_)
            {
                if (node.edges_.find(k) != node.edges_.end())
                {
                    ++deg;
                }
            }

            return  deg;
        }

        size_t degree_out(const key_type& k) const
        {
            auto it = nodes_.find(k);
            if (it == nodes_.end())
            {
                throw std::runtime_error("key not found");
            }

            return it->second.size();
        }

        bool loop(const key_type& k) const
        {
            auto it = nodes_.find(k);
            if (it == nodes_.end())
            {
                throw std::runtime_error("key not found");
            }

            const Node& n = it->second;

            return n.edges_.find(k) != n.edges_.end();
        }

        std::pair<iterator, bool> insert_node(const key_type& k, const value_type& v)
        {
            auto [it, ins] = nodes_.emplace(k, Node(v));

            return {it, ins};
        }

        std::pair<iterator, bool> insert_or_assign_node(const key_type& k, const value_type& v)
        {
            auto [it, ins] = nodes_.emplace(k, Node(v));
            if (!ins)
            {
                it->second.value_ = v;
            }

            return {it, ins};
        }

        std::pair<typename Node::iterator, bool> insert_edge(const std::pair<key_type, key_type>& k, const weight_type& w)
        {
            const key_type& e_from = k.first;
            const key_type& e_to = k.second;

            auto it_from = nodes_.find(e_from);
            auto it_to = nodes_.find(e_to);

            if ((it_from == nodes_.end()) || (it_to == nodes_.end()))
            {
                throw std::runtime_error("'to' or 'from' not found");
            }

            Node& from  = it_from->second;

            auto [it, ins] = from.edges_.emplace(e_to, w);
            return {it, ins};
        }

        std::pair<typename Node::iterator, bool> insert_or_assign_edge(const std::pair<key_type, key_type>& k, const weight_type& w)
        {
            const key_type& e_from = k.first;
            const key_type& e_to = k.second;

            auto it_from = nodes_.find(e_from);
            auto it_to = nodes_.find(e_to);

            if ((it_from == nodes_.end()) || (it_to == nodes_.end()))
            {
                throw std::runtime_error("'to' or 'from' not found");
            }

            Node& from  = it_from->second;

            auto [it, ins] = from.edges_.emplace(e_to, w);
            if (!ins)
            {
                it->second = w;
            }

            return {it, ins};
        }

    private:
        nodes_map nodes_;
    };

    template <typename K, typename V, typename W>
    void swap(Graph<K, V, W>& gr1, Graph<K, V, W>& gr2) noexcept { gr1.swap(gr2); }
}