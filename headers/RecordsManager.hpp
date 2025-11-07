#ifndef __RECORDS_MANAGER_HPP__
#define __RECORDS_MANAGER_HPP__

#include <vector>
#include <string>

struct Record {
    std::string name;
    int score;
};

class RecordsManager
{
public:
    RecordsManager(const std::string& filename);

    void load();
    void save();
    void addRecord(const Record& record);
    const std::vector<Record>& getRecords() const;

private:
    std::string filename_;
    std::vector<Record> records_;
};

#endif // __RECORDS_MANAGER_HPP_

