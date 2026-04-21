#ifndef RECIPEMODEL_H
#define RECIPEMODEL_H

#include <QAbstractTableModel>



class RecipeModel : public QAbstractTableModel
{
    Q_OBJECT
public:
     explicit RecipeModel(QObject *parent = nullptr);
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index,int role = Qt::DisplayRole) const override;
    bool setData(const QModelIndex &index,const QVariant &value,int role = Qt::EditRole) override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;
    QList<QPair<QString, double>> m_recipeData;
};

#endif // RECIPEMODEL_H
