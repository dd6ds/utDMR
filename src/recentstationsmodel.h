// The last few different stations heard, newest first, for the radio page:
// LastHeardModel without own transmissions and without repeated callers.

#ifndef RECENTSTATIONSMODEL_H
#define RECENTSTATIONSMODEL_H

#include <QSortFilterProxyModel>

class LastHeardModel;

class RecentStationsModel : public QSortFilterProxyModel
{
    Q_OBJECT

public:
    explicit RecentStationsModel(LastHeardModel *calls, QObject *parent = nullptr);

protected:
    bool filterAcceptsRow(int sourceRow, const QModelIndex &sourceParent) const override;

private:
    // DMR ID of the caller in that row, 0 for own transmissions and unknown IDs.
    quint32 callerAt(int sourceRow) const;
};

#endif
