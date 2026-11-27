#pragma once

#include <cassert>
#include <typeindex>
#include <unordered_map>

class FrameData {
   public:
    template <typename T>
    void Set(const T& value) {
        m_Entries[std::type_index(typeid(T))] = &value;
    }

    template <typename T>
    [[nodiscard]] const T& Get() const {
        auto it = m_Entries.find(std::type_index(typeid(T)));
        assert(it != m_Entries.end() && "FrameData: type not provided");
        return *static_cast<const T*>(it->second);
    }

    template <typename T>
    [[nodiscard]] const T* TryGet() const {
        auto it = m_Entries.find(std::type_index(typeid(T)));
        return it != m_Entries.end() ? static_cast<const T*>(it->second) : nullptr;
    }

   private:
    std::unordered_map<std::type_index, const void*> m_Entries;
};