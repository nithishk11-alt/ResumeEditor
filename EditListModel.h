#ifndef EDITLISTMODEL_H
#define EDITLISTMODEL_H

#pragma once

#include <QAbstractListModel>
#include <QJsonArray>
#include <QString>
#include <vector>

struct SuggestedEdit {
    QString section;
    QString original;
    QString suggested;
    QString reason;
    bool accepted = true;
};

class EditListModel : public QAbstractListModel {
    Q_OBJECT
public:
    enum Roles {
        SectionRole = Qt::UserRole + 1,
        OriginalRole,
        SuggestedRole,
        ReasonRole,
        AcceptedRole
    };

    explicit EditListModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole) override;
    QHash<int, QByteArray> roleNames() const override;

    void setEdits(const QJsonArray &editsArray);
    void clear();
    QList<SuggestedEdit> acceptedEdits() const;

private:
    std::vector<SuggestedEdit> m_edits;
};


#endif // EDITLISTMODEL_H
