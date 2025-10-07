#include <string>
#include <vector>
#include <map>

class HeatFlow {
  private:
    int initial_temperature;
    int number_of_sections;
    float K;
    std::map<int, float> sources_and_sinks;


  public:
    HeatFlow(int initial_temperature, int number_of_sections, float K, std::map<int, float>& sources_and_sinks) : initial_temperature(initial_temperature),
    number_of_sections(number_of_sections), K(K), sources_and_sinks(sources_and_sinks) {}

    void tick();
    std::vector<int> getRod();

};

