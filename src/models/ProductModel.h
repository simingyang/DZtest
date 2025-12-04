#ifndef PRODUCTMODEL_H
#define PRODUCTMODEL_H

#include <QObject>
#include <QAbstractListModel>
#include <QList>
#include <QJsonObject>

struct Product {
    QString id;
    QString title;
    QString description;
    double price;
    QString imageUrl;
    QString sellerId;
    QString sellerName;
    QString category;
    QString createdAt;
};

class ProductModel : public QAbstractListModel
{
    Q_OBJECT

public:
    enum ProductRoles {
        IdRole = Qt::UserRole + 1,
        TitleRole,
        DescriptionRole,
        PriceRole,
        ImageUrlRole,
        SellerIdRole,
        SellerNameRole,
        CategoryRole,
        CreatedAtRole
    };

    explicit ProductModel(QObject *parent = nullptr);

    // QAbstractItemModel interface
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    // Custom methods
    void addProduct(const Product &product);
    void addProducts(const QList<Product> &products);
    void clear();
    Product getProduct(int index) const;
    void updateProduct(int index, const Product &product);
    void removeProduct(int index);

signals:
    void productCountChanged();

private:
    QList<Product> m_products;
};

#endif // PRODUCTMODEL_H