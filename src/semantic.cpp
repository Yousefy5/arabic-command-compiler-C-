// semantic.cpp - Santa: Semantic Analysis
#include "semantic.h"

void SemanticAnalyzer::report(std::vector<SemanticError>& errors, SemanticErrorKind kind,
                              int line, const std::string& message) {
    errors.push_back({kind, line, "خطأ دلالي (سطر " + std::to_string(line) + "): " + message});
}

// Variable must be declared AND hold a value.
bool SemanticAnalyzer::requireUsable(const std::string& name, int line,
                                     SemanticErrorKind kindIfBad,
                                     std::vector<SemanticError>& errors) {
    if (!table_.isDeclared(name)) {
        report(errors, SemanticErrorKind::UndeclaredVariable, line,
               "المتغير '" + name + "' لم يتم تعريفه");
        return false;
    }
    if (!table_.isInitialized(name)) {
        report(errors, SemanticErrorKind::UninitializedVariable, line,
               "المتغير '" + name + "' ليس له قيمة بعد");
        return false;
    }
    (void)kindIfBad;
    return true;
}

bool SemanticAnalyzer::checkOperand(const Operand& op, int line, SemanticErrorKind kindIfBad,
                                    std::vector<SemanticError>& errors) {
    if (op.isNumber) return true;
    if (op.name.empty()) {
        report(errors, kindIfBad, line, "معامل غير صالح");
        return false;
    }
    return requireUsable(op.name, line, kindIfBad, errors);
}

std::vector<SemanticError> SemanticAnalyzer::analyze(const Statement& s) {
    std::vector<SemanticError> errors;

    switch (s.type) {
    case StmtType::Declare:
        if (table_.isDeclared(s.target)) {
            report(errors, SemanticErrorKind::DuplicateDeclaration, s.line,
                   "المتغير '" + s.target + "' معرّف من قبل");
        } else {
            table_.declare(s.target);
        }
        break;

    case StmtType::Assign: {
        bool ok = true;
        if (!table_.isDeclared(s.target)) {
            report(errors, SemanticErrorKind::UndeclaredVariable, s.line,
                   "المتغير '" + s.target + "' لم يتم تعريفه");
            ok = false;
        }
        if (s.operands.size() != 1) {
            report(errors, SemanticErrorKind::InvalidAssignment, s.line, "الإسناد يحتاج قيمة واحدة");
            ok = false;
        } else if (!checkOperand(s.operands[0], s.line, SemanticErrorKind::InvalidAssignment, errors)) {
            ok = false;
        }
        if (ok) table_.assign(s.target);   // placeholder: Oraby's assign may also take a value
        break;
    }

    case StmtType::Add:
    case StmtType::Subtract: {
        requireUsable(s.target, s.line, SemanticErrorKind::InvalidArithmetic, errors);
        if (s.operands.size() != 1)
            report(errors, SemanticErrorKind::InvalidArithmetic, s.line, "العملية الحسابية تحتاج معاملاً واحداً");
        else
            checkOperand(s.operands[0], s.line, SemanticErrorKind::InvalidArithmetic, errors);
        break;
    }

    case StmtType::Print:
        requireUsable(s.target, s.line, SemanticErrorKind::InvalidPrint, errors);
        break;

    case StmtType::End:
        break;
    }
    return errors;
}

std::vector<SemanticError> SemanticAnalyzer::analyzeProgram(const std::vector<Statement>& program) {
    std::vector<SemanticError> all;
    for (const auto& s : program) {
        auto e = analyze(s);
        all.insert(all.end(), e.begin(), e.end());
    }
    return all;
}
