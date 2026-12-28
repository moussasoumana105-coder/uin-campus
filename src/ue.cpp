#include "uincampus/ue.hpp"
#include <stdexcept>
#include <utility>

namespace uin {

namespace {
const std::shared_ptr<const ModeEvaluation>& examenSeulParDefaut() {
    static const std::shared_ptr<const ModeEvaluation> mode =
        std::make_shared<const ExamenSeul>();
    return mode;
}
} // namespace

UE::UE(std::string code, std::string intitule, int credits, double coefficient,
       std::shared_ptr<const ModeEvaluation> evaluation)
    : code_(std::move(code)),
      intitule_(std::move(intitule)),
      credits_(credits),
      coefficient_(coefficient),
      evaluation_(evaluation ? std::move(evaluation) : examenSeulParDefaut()) {
    if (code_.empty() || intitule_.empty()) {
        throw std::invalid_argument("UE : code et intitulé obligatoires");
    }
    if (credits_ <= 0 || coefficient_ <= 0.0) {
        throw std::invalid_argument("UE : crédits et coefficient strictement positifs");
    }
}

UE::UE(std::string code, std::string intitule, int credits)
    : UE(std::move(code), std::move(intitule), credits,
         static_cast<double>(credits), nullptr) {}

} // namespace uin
