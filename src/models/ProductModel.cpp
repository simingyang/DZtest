#include "ProductModel.h"

ProductModel::ProductModel(QObject *parent)
    : QAbstractListModel(parent)
{
}

int ProductModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid()) {
        return 0;
    }
    return m_products.size();
}

QVariant ProductModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_products.size()) {
        return QVariant();
    }

    const Product &product = m_products.at(index.row());

    switch (role) {
    case IdRole:
        return product.id;
    case TitleRole:
        return product.title;
    case DescriptionRole:
        return product.description;
    case PriceRole:
        return product.price;
    case ImageUrlRole:
        return product.imageUrl;
    case SellerIdRole:
        return product.sellerId;
    case SellerNameRole:
        return product.sellerName;
    case CategoryRole:
        return product.category;
    case CreatedAtRole:
        return product.createdAt;
    default:
        return QVariant();
    }
}

QHash<int, QByteArray> ProductModel::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[IdRole] = "id";
    roles[TitleRole] = "title";
    roles[DescriptionRole] = "description";
    roles[PriceRole] = "price";
    roles[ImageUrlRole] = "imageUrl";
    roles[SellerIdRole] = "sellerId";
    roles[SellerNameRole] = "sellerName";
    roles[CategoryRole] = "category";
    roles[CreatedAtRole] = "createdAt";
    return roles;
}

void ProductModel::addProduct(const Product &product)
{
    beginInsertRows(QModelIndex(), m_products.size(), m_products.size());
    m_products.append(product);
    endInsertRows();
    emit productCountChanged();
}

void ProductModel::addProducts(const QList<Product> &products)
{
    if (products.isEmpty()) {
        return;
    }
    
    int start = m_products.size();
    int end = start + products.size() - 1;
    
    beginInsertRows(QModelIndex(), start, end);
    m_products.append(products);
    endInsertRows();
    emit productCountChanged();
}

void ProductModel::clear()
{
    if (!m_products.isEmpty()) {
        beginResetModel();
        m_products.clear();
        endResetModel();
        emit productCountChanged();
    }
}

Product ProductModel::getProduct(int index) const
{
    if (index >= 0 && index < m_products.size()) {
        return m_products.at(index);
    }
    return Product();
}

void ProductModel::updateProduct(int index, const Product &product)
{
    if (index >= 0 && index < m_products.size()) {
        m_products[index] = product;
        emit dataChanged(createIndex(index, 0), createIndex(index, 0));
    }
}

void ProductModel::removeProduct(int index)
{
    if (index >= 0 && index < m_products.size()) {
        beginRemoveRows(QModelIndex(), index, index);
        m_products.removeAt(index);
        endRemoveRows();
        emit productCountChanged();
    }
}