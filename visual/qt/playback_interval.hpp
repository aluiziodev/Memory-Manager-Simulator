#ifndef MEMSIM_VISUAL_QT_PLAYBACK_INTERVAL_HPP
#define MEMSIM_VISUAL_QT_PLAYBACK_INTERVAL_HPP

#include <QString>

#include <optional>

namespace memsim::visual {

// Converte segundos com ponto ou vírgula em um intervalo de 1 a INT_MAX milissegundos.
std::optional<int> parseInterval(const QString& seconds);

} 

#endif
