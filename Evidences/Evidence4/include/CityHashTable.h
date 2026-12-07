#ifndef EVIDENCE4_CITY_HASH_TABLE_H
#define EVIDENCE4_CITY_HASH_TABLE_H

#include <cstddef>
#include <list>
#include <stdexcept>
#include <string>
#include <vector>

#include "NameNormalizer.h"

enum class CityHashMode {
    PolynomialBase31,
    FirstCharacter
};

struct HashSearchResult {
    bool found = false;
    int value = -1;
    std::size_t comparisons = 0;
};

struct HashInsertResult {
    bool inserted = false;
    int value = -1;
    std::size_t comparisons = 0;
};

struct HashTableStats {
    std::size_t m = 0;
    std::size_t n = 0;
    std::size_t emptyBuckets = 0;
    std::size_t longestList = 0;
    std::size_t rehashes = 0;
    double loadFactor = 0.0;
    double averageSuccessfulSearch = 0.0;
};

struct CityHashEntry {
    std::string key;
    int value = -1;
};

// Tabla hash con encadenamiento para buscar ciudades por nombre normalizado.
class CityHashTable {
private:
    std::vector<std::list<CityHashEntry>> buckets;
    std::size_t itemCount = 0;
    std::size_t rehashCount = 0;
    CityHashMode mode;

    std::size_t hashKey(
        const std::string& key,
        std::size_t capacity
    ) const {
        if (mode == CityHashMode::FirstCharacter) {
            if (key.empty()) {
                return 0;
            }

            return static_cast<unsigned char>(key[0]) % capacity;
        }

        std::size_t value = 0;

        for (unsigned char character : key) {
            value = (value * 31 + character) % capacity;
        }

        return value;
    }

    static bool isPrime(std::size_t number) {
        if (number < 2) {
            return false;
        }

        for (std::size_t divisor = 2;
             divisor * divisor <= number;
             divisor++) {
            if (number % divisor == 0) {
                return false;
            }
        }

        return true;
    }

    static std::size_t nextPrimeAtLeast(std::size_t number) {
        while (!isPrime(number)) {
            number++;
        }

        return number;
    }

    void rehash(std::size_t newCapacity) {
        std::vector<std::list<CityHashEntry>> oldBuckets;
        oldBuckets.swap(buckets);
        buckets.resize(newCapacity);

        for (const std::list<CityHashEntry>& bucket : oldBuckets) {
            for (const CityHashEntry& entry : bucket) {
                const std::size_t index =
                    hashKey(entry.key, buckets.size());
                buckets[index].push_back(entry);
            }
        }

        rehashCount++;
    }

public:
    explicit CityHashTable(
        std::size_t initialCapacity = 11,
        CityHashMode hashMode = CityHashMode::PolynomialBase31
    )
        : buckets(initialCapacity), mode(hashMode) {
        if (initialCapacity == 0) {
            throw std::invalid_argument(
                "El tamano de la tabla debe ser mayor que cero"
            );
        }
    }

    HashSearchResult search(const std::string& cityName) const {
        const std::string key = normalizeCityName(cityName);

        if (key.empty()) {
            return {};
        }

        const std::size_t index = hashKey(key, buckets.size());
        std::size_t comparisons = 0;

        for (const CityHashEntry& entry : buckets[index]) {
            comparisons++;

            if (entry.key == key) {
                return {true, entry.value, comparisons};
            }
        }

        return {false, -1, comparisons};
    }

    HashInsertResult insert(const std::string& cityName, int value) {
        const std::string key = normalizeCityName(cityName);

        if (key.empty()) {
            throw std::invalid_argument(
                "El nombre de la ciudad no puede estar vacio"
            );
        }

        const std::size_t index = hashKey(key, buckets.size());
        std::size_t comparisons = 0;

        for (const CityHashEntry& entry : buckets[index]) {
            comparisons++;

            if (entry.key == key) {
                return {false, entry.value, comparisons};
            }
        }

        buckets[index].push_back({key, value});
        itemCount++;

        if (static_cast<double>(itemCount) / buckets.size() > 0.75) {
            const std::size_t minimumCapacity = buckets.size() * 2;
            rehash(nextPrimeAtLeast(minimumCapacity));
        }

        return {true, value, comparisons};
    }

    HashTableStats stats() const {
        HashTableStats result;
        result.m = buckets.size();
        result.n = itemCount;
        result.rehashes = rehashCount;
        result.loadFactor =
            static_cast<double>(itemCount) / buckets.size();

        std::size_t totalSuccessfulComparisons = 0;

        for (const std::list<CityHashEntry>& bucket : buckets) {
            if (bucket.empty()) {
                result.emptyBuckets++;
            }

            if (bucket.size() > result.longestList) {
                result.longestList = bucket.size();
            }

            for (std::size_t comparisons = 1;
                 comparisons <= bucket.size();
                 comparisons++) {
                totalSuccessfulComparisons += comparisons;
            }
        }

        if (itemCount > 0) {
            result.averageSuccessfulSearch =
                static_cast<double>(totalSuccessfulComparisons) /
                static_cast<double>(itemCount);
        }

        return result;
    }

    std::size_t size() const {
        return itemCount;
    }

    std::size_t capacity() const {
        return buckets.size();
    }

    CityHashMode hashMode() const {
        return mode;
    }
};

#endif