#pragma once
#include <queue>
#include <mutex>
#include <optional>

class ColaDeComandos {
    private:
    std::queue<char> comandos;
    std::mutex mutex;
    
    public:
    void agregar(char tecla) {
        std::lock_guard<std::mutex> bloqueo(mutex);
        comandos.push(tecla);
    }

    std::optional<char> sacar() {
        std::lock_guard<std::mutex> bloqueo(mutex);
        if (comandos.empty()) {
            return std::nullopt;
        }
        char tecla = comandos.front();
        comandos.pop();
        
        return tecla;
    }
};
