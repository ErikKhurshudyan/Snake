#include "../headers/RecordsManager.hpp"
#include "../headers/json.hpp"
#include <fstream>
#include <algorithm>

using json = nlohmann::json;

RecordsManager::RecordsManager(const std::string& filename)
    : filename_(filename)
{}

void
RecordsManager::load()
{
    std::ifstream file(filename_);
    if (!file.is_open()) return;

    json j;
    file >> j;

    records_.clear();
    for (const auto& entry : j) {
        Record r;
        r.name = entry["name"];
        r.score = entry["score"];
        records_.push_back(r);
    }
}

void
RecordsManager::save()
{
    std::ofstream file(filename_);
    json j;

    for (const auto& r : records_) {
        j.push_back({{"name", r.name}, {"score", r.score}});
    }

    file << j.dump(4);
}

void
RecordsManager::addRecord(const Record& record)
{
    records_.push_back(record);

    std::sort(records_.begin(), records_.end(), [](const Record& a, const Record& b) {
        return b.score < a.score;
    });

    if (records_.size() > 10) {
        records_.resize(10);
    }

    save();
}

const std::vector<Record>&
RecordsManager::getRecords() const
{
    return records_;
}

