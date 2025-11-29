/*
** EPITECH PROJECT, 2024
** rtype
** File description:
** View.hpp
*/

#ifndef VIEW_HPP
#define VIEW_HPP

#include <cstdint>
#include <iostream>
#include <map>
#include <ranges>
#include <tuple>
#include <vector>

#include "Entity.hpp"
#include "Family.hpp"
#include "SparseSet.hpp"

namespace ecs {
    inline std::ostream& operator<<(std::ostream& os, const std::vector<ecs::Entity>& vec)
    {
        if (vec.empty())
            return os << "[]";
        os << "[" << vec[0];
        for (size_t i = 1; i < vec.size(); ++i)
            os << ", " << vec[i];
        return os << "]";
    }

    /**
     * @brief Trait to check if T is in the list of types.
     */
    template <typename T, typename... Types>
    struct is_part_of : std::false_type {}; // NOLINT

    /**
     * @brief Recursive case: T is part of the list if it matches the first type or any of the remaining types.
     */
    template <typename T, typename First, typename... Rest>
    struct is_part_of<T, First, Rest...>
        : std::conditional_t<std::is_same_v<T, First>, std::true_type, is_part_of<T, Rest...>> {};

    /**
     * @brief Helper variable template to simplify usage.
     */
    template <typename T, typename... Types>
    inline constexpr bool is_part_of_v = is_part_of<T, Types...>::value; // NOLINT

    /**
     * @brief Define the part_of concept using the is_part_of struct.
     */
    template <typename T, typename... Types>
    concept part_of = is_part_of_v<T, Types...>;

    /**
     * @brief View class to iterate over entities with specific components.
     *
     * @tparam Component The main component type.
     * @tparam Others Other component types.
     */
    template <typename Component, typename... Others>
    class View {
      public:
        using ComponentsTuple = std::tuple<Component, Others...>;

        /**
         * @brief Iterator class to iterate over entities and their components.
         */
        class Iterator {
          public:
            /**
             * @brief Constructor to initialize the iterator.
             *
             * @param entityIdsIterator Iterator to the entity IDs.
             * @param sparse_sets Tuple of pointers to sparse sets for the components.
             */
            Iterator(
                const std::vector<size_t>::iterator entityIdsIterator,
                std::tuple<SparseSet<Component>*, SparseSet<Others>*...> sparse_sets
            )
                : _entityIdsIterator{entityIdsIterator}, _sets{sparse_sets}
            {}

            /**
             * @brief Dereference operator to get the entity and its components.
             *
             * @return A tuple containing the entity and its components.
             */
            std::tuple<const ecs::Entity&, Component&, Others&...> operator*()
            {
                return std::tuple<const Entity&, Component&, Others&...>(
                    *_entityIdsIterator,
                    std::get<SparseSet<Component>*>(_sets)->at(*_entityIdsIterator),
                    std::get<SparseSet<Others>*>(_sets)->at(*_entityIdsIterator)...
                );
            }

            /**
             * @brief Pre-increment operator.
             *
             * @return Reference to the incremented iterator.
             */
            Iterator& operator++()
            {
                ++_entityIdsIterator;
                return *this;
            }

            /**
             * @brief Post-increment operator.
             *
             * @return Copy of the iterator before incrementing.
             */
            Iterator operator++(int)
            {
                Iterator temp = *this;
                ++(*this);
                return temp;
            }

            /**
             * @brief Equality comparison operator.
             *
             * @param other The other iterator to compare with.
             *
             * @return True if the iterators are equal, false otherwise.
             */
            bool operator==(const Iterator& other) const
            {
                return _entityIdsIterator == other._entityIdsIterator;
            }

            /**
             * @brief Inequality comparison operator.
             *
             * @param other The other iterator to compare with.
             *
             * @return True if the iterators are not equal, false otherwise.
             */
            bool operator!=(const Iterator& other) const
            {
                return _entityIdsIterator != other._entityIdsIterator;
            }

          private:
            /**
             * @brief Helper function to get a component of an entity.
             *
             * @tparam T The component type.
             * @param entity The entity to get the component from.
             *
             * @return Reference to the component.
             */
            template <typename T>
            [[nodiscard]] T& get(const ecs::Entity& entity)
            {
                return std::get<SparseSet<T>&>(_sets).at(entity);
            }

            std::vector<size_t>::iterator _entityIdsIterator;
            std::tuple<SparseSet<Component>*, SparseSet<Others>*...> _sets;
            //   std::map<std::size_t, ISparseSet*>& _sparse_sets;
        };

      public:
        /**
         * @brief Constructor to initialize the view with the sparse sets.
         *
         * @param sparse_sets Reference to the map of sparse sets.
         */
        explicit View(std::map<std::size_t, ISparseSet*>& sparse_sets)
            : _typeIds{Family<Component>::id(), Family<Others>::id()...}, _sparseSets{sparse_sets}
        {
            // std::cout << "View types: " << type<Component>::name();
            // ((std::cout << ", " << type<Others>::name()), ...);
            // std::cout << "/n";
            this->refresh();
        }

        /**
         * @brief Destructor to remove the view as an observer from the sparse sets.
         */
        ~View() = default;

        View(const View&) = delete;
        View& operator=(const View&) = delete;
        View(View&&) = delete;
        View& operator=(View&&) = delete;

        /**
         * @brief Refresh the view by querying the entities again.
         */
        void refresh()
        {
            this->queryEntities();
        }

        /**
         * @brief Return an iterator to the beginning.
         *
         * @return Iterator to the beginning.
         */
        Iterator begin()
        {
            if (_entities.empty()) {
                return this->end();
            }

            auto setsTuple = std::make_tuple(
                static_cast<SparseSet<Component>*>(_viewSets.at(Family<Component>::id())),
                static_cast<SparseSet<Others>*>(_viewSets.at(Family<Others>::id()))...
            );

            return Iterator(_entities.begin(), setsTuple);
        }

        /**
         * @brief Return an iterator to the end.
         *
         * @return Iterator to the end.
         */
        Iterator end()
        {
            return Iterator(_entities.end(), std::tuple<SparseSet<Component>*, SparseSet<Others>*...>());
        }

        /**
         * @brief Return the number of entities in the view.
         *
         * @return Number of entities.
         */
        [[nodiscard]] std::size_t size() const
        {
            return _entities.size();
        }

        /**
         * @brief Iterate over each entity and its components, applying the given function.
         *
         * @tparam Func The type of the function to apply.
         * @param func The function to apply to each entity and its components.
         */
        template <typename Func>
        void each(Func&& func) // NOLINT
        {
            // std::cout << "each with entities: " << _entities << "/n";
            for (auto it = this->begin(); it != this->end(); ++it) {
                std::apply(
                    [&](const Entity& entity, Component& comp, Others&... rest) {
                        if constexpr (std::is_invocable_v<Func, Entity, Component&, Others&...>) {
                            func(entity, comp, rest...);
                        } else {
                            func(comp, rest...);
                        }
                    },
                    *it
                );
            }
        }

        /**
         * @brief Get a component of an entity.
         *
         * @tparam T The component type (must be part of the view).
         * @param entity The entity to get the component from.
         *
         * @return Reference to the component.
         */
        template <typename T>
            requires part_of<T, Component, Others...>
        [[nodiscard]] T& get(const ecs::Entity& entity)
        {
            return static_cast<SparseSet<T>&>(*_viewSets.at(Family<T>::id())).at(entity);
        }

        /**
         * @brief Return a vector of tuples containing each entity and its components.
         *
         * @return Vector of tuples with entities and their components.
         */
        std::vector<std::tuple<Entity, Component&, Others&...>> each()
        {
            std::vector<std::tuple<Entity, Component&, Others&...>> result;
            for (auto tuple : *this) {
                result.push_back(tuple);
            }
            return result;
        }

        /**
         * @brief Return a vector of entities in the view.
         *
         * @return Vector of entities.
         */
        [[nodiscard]] std::vector<Entity> entities() const noexcept
        {
            return _entities;
        }

        /**
         * @brief Output stream operator to print the view.
         *
         * @param os The output stream.
         * @param view The view to print.
         *
         * @return Reference to the output stream.
         */
        friend std::ostream& operator<<(std::ostream& os, const View& view)
        {
            std::vector<Entity> identifiers = view._typeIds;
            if (identifiers.empty())
                return os;
            os << "Template ids:" << "/n" << identifiers[0];
            identifiers.erase(identifiers.begin());
            for (const auto id : identifiers)
                os << ", " << id;
            os << "/n";
            os << "Entities:" << "/n";
            auto entities = view._entities;
            if (entities.empty())
                return os;
            os << entities[0];
            entities.erase(entities.begin());
            for (const auto entity : entities)
                os << ", " << entity;
            os << "/n";
            return os;
        }

        // template <typename ExcludedComponent, typename... OtherExcluded>
        // View& exclude()
        // {
        //   for (const auto id : {Family<ExcludedComponent>::id(), Family<OtherExcluded>::id()...}) {
        //     if (_view_sets.contains(id))
        //       _view_sets.erase(id);
        //   }
        //   this->refresh();
        //   return *this;
        // }

        void displaySets()
        {
            for (const auto& [id, set] : _viewSets) {
                std::cout << "Sparse set for component " << id << "/n";
                set->display();
            }
        }

      private:
        std::map<std::size_t, ISparseSet*>& _sparseSets;
        std::map<std::size_t, ISparseSet*> _viewSets;
        std::vector<std::size_t> _typeIds;
        std::vector<Entity> _entities;

      private:
        /**
         * @brief Query the entities that have the required components.
         */
        void queryEntities()
        {
            const std::vector<Entity>* smallestEntitiesList = nullptr;
            std::size_t minimum = std::numeric_limits<std::size_t>::max();

            for (const auto& id : _typeIds) {
                if (!_sparseSets.contains(id)) {
                    _entities.clear();
                    return;
                }
                const auto& set = _sparseSets.at(id);
                _viewSets[id] = set;
                const auto& list = set->entities();

                if (list.size() < minimum) {
                    minimum = list.size();
                    smallestEntitiesList = &list;
                }
            }

            std::vector<Entity> result;
            result.reserve(smallestEntitiesList->size());

            for (const auto& entity : *smallestEntitiesList) {
                bool foundInAll = true;
                for (const auto& [id, set] : _viewSets) {
                    if (!set->contains(entity)) {
                        foundInAll = false;
                        break;
                    }
                }

                if (foundInAll) {
                    result.push_back(entity);
                }
            }

            _entities = result;
        }
    };

} // namespace ecs

#endif // VIEW_HPP
