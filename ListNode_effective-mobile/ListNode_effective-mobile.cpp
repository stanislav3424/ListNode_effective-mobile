
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <bitset>
#include "ListSerialization.h"

#define INDEX_NONE -1

int main()
{
    ListSerialization List;
    std::vector<std::pair<std::string, int>> Pairs;

    // Read data from inlet.in
    std::ifstream InFile("inlet.in");
    if (!InFile.is_open())
        return 1;
    for (std::string Line; std::getline(InFile, Line);)
    {
        if (Line.empty())
            break;

        std::string Data;
        int         RandIndex = INDEX_NONE;
        for (size_t Index = 0; Index < Line.size(); ++Index)
            if (Line[Index] == ';')
            {
                Data      = Line.substr(0, Index);
                RandIndex = std::stoi(Line.substr(Index + 1));
                Pairs.push_back(std::pair<std::string, int>(Data, RandIndex));
                break;
            }
    }

    // Add nodes to list
    for (auto& Pair : Pairs)
        auto Index = List.Add(Pair.first);

    int CurrentIndex = 0;
    for (auto& Pair : Pairs)
    {
        List.SetRandByIndex(CurrentIndex, Pair.second);
        ++CurrentIndex;
    }
        
    // Write bit data to outlet.out
    std::ofstream OutFile("outlet.out");
    if (!OutFile.is_open())
        return 2;
    
    auto SerializeStr = List.Serialize();

    for (auto const& Char : SerializeStr)
        OutFile << std::bitset<8>(Char).to_string();

    // For debug
    //std::cout << SerializeStr;

    return 0;
}
