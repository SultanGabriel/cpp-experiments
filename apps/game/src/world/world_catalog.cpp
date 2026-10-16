#include "world_catalog.h"

QVector<AirportOption> WorldCatalog::airports() const
{
    return {
        {"EDDF", "Frankfurt Main", "Frankfurt", "Germany", "Central Europe",
         "International hub", "364 ft", "13,123 ft", "Concrete", 4, true, true},
        {"EDDM", "Munich", "Munich", "Germany", "Central Europe",
         "International hub", "1,487 ft", "13,123 ft", "Concrete", 2, true, true},
        {"EGLL", "London Heathrow", "London", "United Kingdom", "Western Europe",
         "International hub", "83 ft", "12,799 ft", "Asphalt", 2, true, true},
        {"KJFK", "John F. Kennedy International", "New York", "United States", "North America",
         "International hub", "13 ft", "14,511 ft", "Asphalt", 4, true, true},
        {"LOWW", "Vienna International", "Vienna", "Austria", "Central Europe",
         "Regional hub", "600 ft", "11,483 ft", "Asphalt", 2, true, true},
        {"LSZH", "Zurich", "Zurich", "Switzerland", "Central Europe",
         "Regional hub", "1,416 ft", "12,139 ft", "Asphalt", 3, true, true},
        {"LFPG", "Paris Charles de Gaulle", "Paris", "France", "Western Europe",
         "International hub", "392 ft", "13,829 ft", "Concrete", 4, true, true},
        {"LIRF", "Rome Fiumicino", "Rome", "Italy", "Southern Europe",
         "International hub", "15 ft", "12,008 ft", "Asphalt", 3, true, true},
        {"KSEA", "Seattle-Tacoma International", "Seattle", "United States", "North America",
         "Regional hub", "433 ft", "11,901 ft", "Concrete", 3, true, true},
        {"NZCH", "Christchurch", "Christchurch", "New Zealand", "Oceania",
         "Regional hub", "123 ft", "10,787 ft", "Asphalt", 2, true, true},
    };
}

QString WorldCatalog::worldName() const
{
    return "Open World Prototype";
}
