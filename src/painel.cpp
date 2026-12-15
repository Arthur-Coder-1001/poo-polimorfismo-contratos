#include "painel.hpp"
#include <iomanip>
#include <sstream>

std::string linhaPainel(const Sensor& sensor) {
    // So o contrato Sensor e consultado: valor(), unidade() e emAlerta() sao
    // virtuais, entao a implementacao concreta e escolhida em tempo de execucao.
    std::ostringstream linha;
    linha << sensor.tag() << ": "
          << std::fixed << std::setprecision(1) << sensor.valor() << ' '
          << sensor.unidade() << " | "
          << (sensor.emAlerta() ? "ALERTA" : "OK");
    return linha.str();
}
