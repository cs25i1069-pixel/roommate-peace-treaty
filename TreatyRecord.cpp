#include "TreatyRecord.h"

// ============================================================================
// TreatyRecord Implementation
// ============================================================================

TreatyRecord::TreatyRecord(const std::string& category)
    : categoryLabel(category) {}

const std::string& TreatyRecord::getCategoryLabel() const noexcept {
    return categoryLabel;
}

void TreatyRecord::printFormattedField(std::ostream& os, const std::string& label, const std::string& value) const {
    // Stream manipulators: std::left, std::setw(), std::setfill(' ')
    os << "  " << std::left << std::setw(12) << std::setfill(' ') << label
       << ": " << value << "\n";
}

// ============================================================================
// AuditBase Implementation
// ============================================================================

AuditBase::AuditBase() noexcept
    : revisionCount(0) {}

void AuditBase::incrementRevision() noexcept {
    ++revisionCount;
}

int AuditBase::getRevisionCount() const noexcept {
    return revisionCount;
}

// ============================================================================
// StreamStateHelper Implementation
// ============================================================================

bool StreamStateHelper::isStreamGood(const std::istream& in) const noexcept {
    return in.good();
}

bool StreamStateHelper::isStreamFail(const std::istream& in) const noexcept {
    return in.fail();
}

bool StreamStateHelper::isStreamEof(const std::istream& in) const noexcept {
    return in.eof();
}

void StreamStateHelper::resetInputStream(std::istream& in) const {
    // Clear error state flags (failbit/eofbit) and discard invalid buffered input
    in.clear();
    in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void StreamStateHelper::flushLineRemainder(std::istream& in) const {
    if (in.good()) {
        in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}
