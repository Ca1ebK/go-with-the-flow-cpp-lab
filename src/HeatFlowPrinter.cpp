#include "HeatFlowPrinter.hpp"

std::string HeatFlowPrinter::prettyPrint() {
   int len = hf.getConfig().getNumberOfSections();

   // Build a border
   std::string border = "+";
   for (int i = 0; i < len; i++) {
      // Floats to one decimal place
      std::ostringstream oss;
      oss << std::fixed << std::setprecision(1) << hf.getRod().at(i);
      border += std::string(oss.str().length() + 2, '-') + "+";
   }
   border += "\n";

   // Row of temperatures
   std::string row = "|";
   for (int i = 0; i < len; i++) {
      // Floats to one decimal place
      std::ostringstream oss;
      oss << std::fixed << std::setprecision(1) << hf.getRod().at(i);
      row += " " + oss.str() + " |";
   }
   row += "\n";

   std::cout << border + row + border << std::endl;
   return border + row + border;
}
