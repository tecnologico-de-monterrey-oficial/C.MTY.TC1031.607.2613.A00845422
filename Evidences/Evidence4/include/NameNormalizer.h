#ifndef EVIDENCE4_NAME_NORMALIZER_H
#define EVIDENCE4_NAME_NORMALIZER_H

#include <cstddef>
#include <cstdint>
#include <string>

// Lee un carácter UTF-8 y devuelve su punto de código.
inline std::uint32_t readUtf8CodePoint(
    const std::string& text,
    std::size_t& position
) {
    const unsigned char first =
        static_cast<unsigned char>(text[position]);
    position++;

    if (first <= 0x7F) {
        return first;
    }

    if ((first & 0xE0) == 0xC0 && position < text.size()) {
        const unsigned char second =
            static_cast<unsigned char>(text[position]);

        if ((second & 0xC0) == 0x80) {
            position++;
            return (static_cast<std::uint32_t>(first & 0x1F) << 6) |
                   static_cast<std::uint32_t>(second & 0x3F);
        }
    }

    if ((first & 0xF0) == 0xE0 && position + 1 < text.size()) {
        const unsigned char second =
            static_cast<unsigned char>(text[position]);
        const unsigned char third =
            static_cast<unsigned char>(text[position + 1]);

        if ((second & 0xC0) == 0x80 && (third & 0xC0) == 0x80) {
            position += 2;
            return (static_cast<std::uint32_t>(first & 0x0F) << 12) |
                   (static_cast<std::uint32_t>(second & 0x3F) << 6) |
                   static_cast<std::uint32_t>(third & 0x3F);
        }
    }

    if ((first & 0xF8) == 0xF0 && position + 2 < text.size()) {
        const unsigned char second =
            static_cast<unsigned char>(text[position]);
        const unsigned char third =
            static_cast<unsigned char>(text[position + 1]);
        const unsigned char fourth =
            static_cast<unsigned char>(text[position + 2]);

        if ((second & 0xC0) == 0x80 &&
            (third & 0xC0) == 0x80 &&
            (fourth & 0xC0) == 0x80) {
            position += 3;
            return (static_cast<std::uint32_t>(first & 0x07) << 18) |
                   (static_cast<std::uint32_t>(second & 0x3F) << 12) |
                   (static_cast<std::uint32_t>(third & 0x3F) << 6) |
                   static_cast<std::uint32_t>(fourth & 0x3F);
        }
    }

    // Conserva el byte inválido como carácter independiente.
    return first;
}

// Agrega una versión sin acento de los caracteres latinos más comunes.
inline bool appendLatinReplacement(
    std::uint32_t codePoint,
    std::string& result
) {
    if ((codePoint >= 0x00C0 && codePoint <= 0x00C5) ||
        (codePoint >= 0x00E0 && codePoint <= 0x00E5)) {
        result += 'a';
        return true;
    }

    if (codePoint == 0x00C7 || codePoint == 0x00E7) {
        result += 'c';
        return true;
    }

    if ((codePoint >= 0x00C8 && codePoint <= 0x00CB) ||
        (codePoint >= 0x00E8 && codePoint <= 0x00EB)) {
        result += 'e';
        return true;
    }

    if ((codePoint >= 0x00CC && codePoint <= 0x00CF) ||
        (codePoint >= 0x00EC && codePoint <= 0x00EF)) {
        result += 'i';
        return true;
    }

    if (codePoint == 0x00D1 || codePoint == 0x00F1) {
        result += 'n';
        return true;
    }

    if ((codePoint >= 0x00D2 && codePoint <= 0x00D6) ||
        codePoint == 0x00D8 ||
        (codePoint >= 0x00F2 && codePoint <= 0x00F6) ||
        codePoint == 0x00F8) {
        result += 'o';
        return true;
    }

    if ((codePoint >= 0x00D9 && codePoint <= 0x00DC) ||
        (codePoint >= 0x00F9 && codePoint <= 0x00FC)) {
        result += 'u';
        return true;
    }

    if (codePoint == 0x00DD ||
        codePoint == 0x00FD ||
        codePoint == 0x00FF ||
        codePoint == 0x0178) {
        result += 'y';
        return true;
    }

    switch (codePoint) {
        case 0x00C6:
        case 0x00E6:
            result += "ae";
            return true;

        case 0x00DF:
            result += "ss";
            return true;

        case 0x00D0:
        case 0x00F0:
        case 0x0110:
        case 0x0111:
            result += 'd';
            return true;

        case 0x00DE:
        case 0x00FE:
            result += "th";
            return true;

        case 0x0152:
        case 0x0153:
            result += "oe";
            return true;

        case 0x0141:
        case 0x0142:
            result += 'l';
            return true;

        case 0x0131:
            result += 'i';
            return true;

        case 0x0106:
        case 0x0107:
        case 0x010C:
        case 0x010D:
            result += 'c';
            return true;

        case 0x0118:
        case 0x0119:
        case 0x011A:
        case 0x011B:
            result += 'e';
            return true;

        case 0x0143:
        case 0x0144:
        case 0x0147:
        case 0x0148:
            result += 'n';
            return true;

        case 0x015A:
        case 0x015B:
        case 0x0160:
        case 0x0161:
            result += 's';
            return true;

        case 0x017D:
        case 0x017E:
            result += 'z';
            return true;

        case 0x016E:
        case 0x016F:
            result += 'u';
            return true;

        default:
            return false;
    }
}

// Convierte a minúsculas y elimina los acentos de nombres de ciudades.
inline std::string normalizeCityName(const std::string& name) {
    std::string result;
    std::size_t position = 0;

    while (position < name.size()) {
        const std::size_t characterStart = position;
        const std::uint32_t codePoint =
            readUtf8CodePoint(name, position);

        if (codePoint >= 'A' && codePoint <= 'Z') {
            result += static_cast<char>(codePoint - 'A' + 'a');
            continue;
        }

        if (codePoint >= 'a' && codePoint <= 'z') {
            result += static_cast<char>(codePoint);
            continue;
        }

        // Ignora marcas combinadas de acento en texto Unicode descompuesto.
        if (codePoint >= 0x0300 && codePoint <= 0x036F) {
            continue;
        }

        if (appendLatinReplacement(codePoint, result)) {
            continue;
        }

        // Conserva espacios, signos y caracteres que no se transliteran.
        result.append(name, characterStart, position - characterStart);
    }

    return result;
}

#endif