#include "recipemodel.h"

RecipeModel::RecipeModel(QObject *parent)
    : QAbstractTableModel(parent)
{
    // 初始化一些示例配方数据


        m_recipeData.append(qMakePair(QStringLiteral("温度"), 80.0));
        m_recipeData.append(qMakePair(QStringLiteral("压力"), 0.5));
        m_recipeData.append(qMakePair(QStringLiteral("转速"), 1200.0));
        m_recipeData.append(qMakePair(QStringLiteral("流量"), 3.2));
}


int RecipeModel::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return m_recipeData.size();
}

int RecipeModel::columnCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return 2;  // 两列：参数名，数值
}

QVariant RecipeModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid()) return QVariant();
    if (index.row() < 0 || index.row() >= m_recipeData.size()) return QVariant();

    if (role == Qt::DisplayRole || role == Qt::EditRole) {
        if (index.column() == 0) {
            return m_recipeData[index.row()].first;   // 参数名
        } else if (index.column() == 1) {
            return m_recipeData[index.row()].second;  // 参数值
        }
    }
    return QVariant();
}

bool RecipeModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if (!index.isValid() || role != Qt::EditRole) return false;
    if (index.column() == 1) {
        bool ok;
        double newVal = value.toDouble(&ok);
        if (ok) {
            m_recipeData[index.row()].second = newVal;
            emit dataChanged(index, index);
            return true;
        }
    }
    return false;
}

Qt::ItemFlags RecipeModel::flags(const QModelIndex &index) const
{
    if (!index.isValid()) return Qt::NoItemFlags;
    if (index.column() == 1) {
        return Qt::ItemIsEditable | QAbstractTableModel::flags(index);
    }
    return QAbstractTableModel::flags(index);
}


