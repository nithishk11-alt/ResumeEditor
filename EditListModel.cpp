
#include "EditListModel.h"
#include <QJsonObject>

EditListModel::EditListModel(QObject *parent) : QAbstractListModel(parent) {}

int EditListModel::rowCount(const QModelIndex &parent) const {
    return parent.isValid() ? 0 : static_cast<int>(m_edits.size());
}

QVariant EditListModel::data(const QModelIndex &index, int role) const {
    if (!index.isValid() || index.row() < 0 || index.row() >= static_cast<int>(m_edits.size()))
        return {};

    const auto &e = m_edits[index.row()];
    switch (role) {
    case SectionRole:   return e.section;
    case OriginalRole:  return e.original;
    case SuggestedRole: return e.suggested;
    case ReasonRole:    return e.reason;
    case AcceptedRole:  return e.accepted;
    default:            return {};
    }
}

bool EditListModel::setData(const QModelIndex &index, const QVariant &value, int role) {
    if (!index.isValid() || role != AcceptedRole)
        return false;

    auto &e = m_edits[index.row()];
    const bool newVal = value.toBool();
    if (e.accepted == newVal)
        return false;

    e.accepted = newVal;
    emit dataChanged(index, index, {AcceptedRole});
    return true;
}

QHash<int, QByteArray> EditListModel::roleNames() const {
    return {
        {SectionRole,   "section"},
        {OriginalRole,  "original"},
        {SuggestedRole, "suggested"},
        {ReasonRole,    "reason"},
        {AcceptedRole,  "accepted"}
    };
}

void EditListModel::setEdits(const QJsonArray &editsArray) {
    beginResetModel();
    m_edits.clear();
    for (const auto &val : editsArray) {
        const auto obj = val.toObject();
        SuggestedEdit e;
        e.section   = obj["section"].toString();
        e.original  = obj["original"].toString();
        e.suggested = obj["suggested"].toString();
        e.reason    = obj["reason"].toString();
        e.accepted  = true;
        m_edits.push_back(std::move(e));
    }
    endResetModel();
}

void EditListModel::clear() {
    beginResetModel();
    m_edits.clear();
    endResetModel();
}

QList<SuggestedEdit> EditListModel::acceptedEdits() const {
    QList<SuggestedEdit> out;
    for (const auto &e : m_edits) {
        if (e.accepted) out.append(e);
    }
    return out;
}