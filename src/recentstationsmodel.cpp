// Recently heard stations, see recentstationsmodel.h.

#include "recentstationsmodel.h"

#include <QSet>

#include "lastheardmodel.h"

namespace {

// Enough to recall who is in the QSO without crowding the radio page.
constexpr int kMaxStations = 3;

} // namespace

RecentStationsModel::RecentStationsModel(LastHeardModel *calls, QObject *parent)
    : QSortFilterProxyModel(parent)
{
    setSourceModel(calls);
    // Whether a row is shown depends on the rows above it, so every change
    // to the list can move other rows in or out.
    const auto refilter = [this] { invalidateFilter(); };
    connect(calls, &QAbstractItemModel::rowsInserted, this, refilter);
    connect(calls, &QAbstractItemModel::rowsRemoved, this, refilter);
    connect(calls, &QAbstractItemModel::dataChanged, this, refilter);
}

bool RecentStationsModel::filterAcceptsRow(int sourceRow, const QModelIndex &) const
{
    const quint32 caller = callerAt(sourceRow);
    if (caller == 0)
        return false;
    QSet<quint32> newer;
    for (int row = 0; row < sourceRow; ++row) {
        const quint32 other = callerAt(row);
        if (other == caller)
            return false;
        if (other != 0)
            newer.insert(other);
        if (newer.size() >= kMaxStations)
            return false;
    }
    return true;
}

quint32 RecentStationsModel::callerAt(int sourceRow) const
{
    const QModelIndex index = sourceModel()->index(sourceRow, 0);
    if (index.data(LastHeardModel::OutgoingRole).toBool())
        return 0;
    return index.data(LastHeardModel::SourceIdRole).toUInt();
}
