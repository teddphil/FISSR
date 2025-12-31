#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <numeric>
#include <algorithm>

struct Bond {
    std::string isin;
    std::string sector;
    double duration;
    double price;
    double yield;
};
class PortfolioRebalancer {
public:
    struct PortfolioItem {
        Bond bond;
        double weight;
    };
    std::vector<PortfolioItem> proposeOrderList(const std::vector<Bond>& universe, 
                                               const std::map<std::string, double>& targetSectorWeights,
                                               double targetDuration) {
        
        std::vector<PortfolioItem> proposedPortfolio;
        std::cout << "[INFO] Initiating event-based rebalance algorithm..." << std::endl;

        // 1. Stratification: Group universe by sector
        std::map<std::string, std::vector<Bond>> strata;
        for (const auto& bond : universe) {
            strata[bond.sector].push_back(bond);
        }

        // 2. Sampling: Select most liquid/representative bonds per stratum
        for (auto const& [sector, weight] : targetSectorWeights) {
            if (strata.find(sector) != strata.end()) {
                // Optimization: Pick the bond in the sector closest to the average duration
                // (Simpler heuristic for a 'desk tool' prototype)
                auto& sectorBonds = strata[sector];
                auto bestBond = *std::min_element(sectorBonds.begin(), sectorBonds.end(),
                    [targetDuration](const Bond& a, const Bond& b) {
                        return std::abs(a.duration - targetDuration) < std::abs(b.duration - targetDuration);
                    });

                proposedPortfolio.push_back({bestBond, weight});
            }
        }

        return proposedPortfolio;
    }

    void printAnalytics(const std::vector<PortfolioItem>& portfolio) {
        double totalDuration = 0;
        std::cout << "\n--- Proposed Order List Analytics ---\n";
        for (const auto& item : portfolio) {
            std::cout << "BUY | ISIN: " << item.bond.isin 
                      << " | Sector: " << item.bond.sector 
                      << " | Weight: " << item.weight * 100 << "%" << std::endl;
            totalDuration += item.bond.duration * item.weight;
        }
        std::cout << "Final Portfolio Duration: " << totalDuration << std::endl;
    }
};

int main() {
    // Mock Data: Financial Universe
    std::vector<Bond> universe = {
        {"US001", "Treasury", 7.2, 98.5, 4.2},
        {"US002", "Treasury", 2.1, 101.2, 3.8},
        {"CORP01", "Tech", 4.5, 95.0, 5.5},
        {"CORP02", "Finance", 5.1, 99.0, 5.2}
    };

    // Benchmark Targets (e.g., from an Index Provider)
    std::map<std::string, double> targetSectorWeights = {
        {"Treasury", 0.60},
        {"Tech", 0.20},
        {"Finance", 0.20}
    };
    double targetDuration = 5.5;

    PortfolioRebalancer algo;
    auto orders = algo.proposeOrderList(universe, targetSectorWeights, targetDuration);
    algo.printAnalytics(orders);

    return 0;
}