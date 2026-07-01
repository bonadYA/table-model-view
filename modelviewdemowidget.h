#ifndef MODELVIEWDEMOWIDGET_H
#define MODELVIEWDEMOWIDGET_H

#include <QWidget>
#include <QFile>
#include <QTextStream>
#include <QAbstractTableModel>


class QTableView;
class QLineEdit;

class PersonsModel1;
class PersonsModel2;

// ********************************************************************************
class ModelViewDemoWidget : public QWidget {
    Q_OBJECT

public:
    ModelViewDemoWidget( QWidget* parent = 0 );
    ~ModelViewDemoWidget();

private slots:
    void onLoad1();
    void onLoad2();
    void onSave();

private:

    QTableView* m_view;
    PersonsModel1* m_model1;
    PersonsModel2* m_model2;

};

// ********************************************************************************
class PersonsModel1 : public QAbstractTableModel {
    Q_OBJECT
public:
    PersonsModel1( QObject* parent = 0 );
    int rowCount( const QModelIndex& parent ) const;
    int columnCount( const QModelIndex& parent ) const;
    QVariant data( const QModelIndex& index, int role ) const;
    bool setData( const QModelIndex& index, const QVariant& value, int role );
    QVariant headerData( int section, Qt::Orientation orientation, int role ) const;
    Qt::ItemFlags flags( const QModelIndex& index ) const;
    void appendPersons(const QString& surname, const QString& tel1, const QString& tel2);
    friend QTextStream& operator<<(QTextStream&,const PersonsModel1&);
    void clear();
private:
    enum Column {
        SURNAME = 0,
        TEL1,
        TEL2,
        SELECTED,
    };

    typedef QHash< Column, QVariant > PersonData;
    typedef QList< PersonData > Persons;
    Persons m_persons;

};

class PersonsModel2 : public QAbstractTableModel {
    Q_OBJECT
public:
    PersonsModel2( QObject* parent = 0 );

    int rowCount( const QModelIndex& parent ) const;
    int columnCount( const QModelIndex& parent ) const;
    QVariant data( const QModelIndex& index, int role ) const;
    bool setData( const QModelIndex& index, const QVariant& value, int role );
    QVariant headerData( int section, Qt::Orientation orientation, int role ) const;
    Qt::ItemFlags flags( const QModelIndex& index ) const;
   // void savePerson();
    void appendPersons(const QString& surname, const QString& addr, const QString& tel2);
    friend QTextStream& operator<<(QTextStream&,const PersonsModel2&);
    void clear();
public slots:
    // void removeSelected();

private:
    enum Column {
        SURNAME = 0,
        ADDR,
        TEL1,
        SELECTED,
    };

    typedef QHash< Column, QVariant > PersonData;
    typedef QList< PersonData > Persons;
    Persons m_persons;

};



#endif // MODELVIEWDEMOWIDGET_H
