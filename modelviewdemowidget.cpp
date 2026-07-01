#include "modelviewdemowidget.h"
#include <QFile>
#include <QTextStream>
#include <QTableView>
#include <QHeaderView>
#include <QLayout>
#include <QDebug>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QToolBar>
#include <QIcon>
#include <QShortCut>
#include <QFileDialog>

// ********************************************************************************
ModelViewDemoWidget::ModelViewDemoWidget( QWidget* parent ) : QWidget( parent ) {
    QVBoxLayout* mainLayout = new QVBoxLayout;
    setLayout( mainLayout );
    m_model1=new PersonsModel1;
    m_model2=new PersonsModel2;
    m_view = new QTableView;
    m_view->horizontalHeader()->setSectionResizeMode( QHeaderView::Stretch );
    mainLayout->addWidget( m_view );

    QGridLayout* panelLayout = new QGridLayout;
    mainLayout->addLayout( panelLayout );
    QIcon saveIcon = style()->standardIcon(QStyle::SP_DialogSaveButton);
    QToolBar* toolBar= new QToolBar(this);
    mainLayout->addWidget(toolBar);
    QAction* save = toolBar->addAction(saveIcon,tr("Сохранить"));
    save->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_S));
    connect(save,SIGNAL(triggered()),SLOT(onSave()));


    QPushButton* bnLoad1 = new QPushButton( tr( "Загрузить 1" ) );
    connect( bnLoad1, SIGNAL( clicked() ), SLOT( onLoad1() ) );
    panelLayout->addWidget( bnLoad1, 1, 1 );

    QPushButton* bnLoad2 = new QPushButton( tr( "Загрузить 2" ) );

    connect( bnLoad2, SIGNAL( clicked() ), SLOT( onLoad2() ) );
    panelLayout->addWidget( bnLoad2, 1, 2 );

    QPushButton* bnShow1 = new QPushButton( tr( "Показать 1" ) );
    //connect( bnShow1, SIGNAL( clicked() ), SLOT( onShow1() ) );
    connect( bnShow1, &QPushButton::clicked,this,[this](){m_view->setModel( m_model1);});
    panelLayout->addWidget( bnShow1, 2, 1 );

    QPushButton* bnShow2 = new QPushButton( tr( "Показать 2" ) );
    connect( bnShow2, &QPushButton::clicked,this,[this](){m_view->setModel(m_model2);} );
    panelLayout->addWidget( bnShow2, 2, 2 );
    resize( 800, 600 );
}

ModelViewDemoWidget::~ModelViewDemoWidget() {
}

void ModelViewDemoWidget::onLoad1() {
    m_model1->clear();
    QString fileName=QFileDialog::getOpenFileName(this,tr("Выберите файл"),"A",tr("Текстовые файлы (*.txt)"));
    if(fileName.isEmpty()){
        return;
    }
    QFile inFile(fileName);
    QTextStream inStream;
    if (inFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        inStream.setDevice(&inFile);
        QString name;
        QString tel1;
        QString tel2;

        while(inStream >> name){
            inStream >>tel1;
            inStream >>tel2;
            m_model1->appendPersons(
                name,
                tel1,
                tel2
                );}
    }
    else {
        qDebug()<<"cannot open this file";
    }
    inFile.close();
}



void ModelViewDemoWidget::onLoad2() {
    m_model2->clear();
    QString fileName=QFileDialog::getOpenFileName(this,tr("Выберите файл"),"A",tr("Текстовые файлы (*.txt)"));
    if(fileName.isEmpty()){
        return;
    }
    QFile inFile(fileName);
    QTextStream inStream;
    if (inFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        inStream.setDevice(&inFile);
        QString name;
        QString addr;
        QString tel1;

        while(inStream >> name){
            inStream >>addr;
            inStream >>tel1;
            m_model2->appendPersons(
                name,
                addr,
                tel1
                );}
    }
    else {
        qDebug()<<"cannot open this file";
    }
    inFile.close();
}

void ModelViewDemoWidget::onSave(){
    QString fileName=QFileDialog::getSaveFileName(this,tr("Выберите файл"),"A",tr("Текстовые файлы (*.txt)"));
    if (fileName.isEmpty()){
        return;
    }
    QFile save(fileName);
    QTextStream saveStream;
    if (save.open(QIODevice::WriteOnly | QIODevice::Text)) {
        saveStream.setDevice(&save);
        if (m_view->model()==m_model1){
            saveStream<<(*(m_model1));
        }
        if (m_view->model()==m_model2){
            saveStream<<(*(m_model2));
        }
    }
    else {
        qDebug()<<"cannot open this file";
    }


    save.close();
}

// ********************************************************************************
PersonsModel1::PersonsModel1( QObject* parent ) : QAbstractTableModel( parent ) {
}

int PersonsModel1::rowCount( const QModelIndex& parent ) const {
    Q_UNUSED( parent )
    return m_persons.count();
}

int PersonsModel1::columnCount( const QModelIndex& parent ) const {
    Q_UNUSED( parent )
    return SELECTED;
}

PersonsModel2::PersonsModel2( QObject* parent ) : QAbstractTableModel( parent ) {
}

int PersonsModel2::rowCount( const QModelIndex& parent ) const {
    Q_UNUSED( parent )
    return m_persons.count();
}

int PersonsModel2::columnCount( const QModelIndex& parent ) const {
    Q_UNUSED( parent )
    return SELECTED;
}

QVariant PersonsModel1::data( const QModelIndex& index, int role ) const {
    if(
        !index.isValid() ||
        m_persons.count() <= index.row() ||
        ( role != Qt::DisplayRole && role != Qt::EditRole )
    ) {
        return QVariant();
    }

    return m_persons[ index.row() ][ Column( index.column() ) ];
}

QVariant PersonsModel2::data( const QModelIndex& index, int role ) const {
    if(
        !index.isValid() ||
        m_persons.count() <= index.row() ||
        ( role != Qt::DisplayRole && role != Qt::EditRole )
        ) {
        return QVariant();
    }

    return m_persons[ index.row() ][ Column( index.column() ) ];
}


bool PersonsModel1::setData( const QModelIndex& index, const QVariant& value, int role ) {
    if( !index.isValid() || role != Qt::EditRole || m_persons.count() <= index.row() ) {
        return false;
    }

    m_persons[ index.row() ][ Column( index.column() ) ] = value;
    emit dataChanged( index, index );

    return true;
}

bool PersonsModel2::setData( const QModelIndex& index, const QVariant& value, int role ) {
    if( !index.isValid() || role != Qt::EditRole || m_persons.count() <= index.row() ) {
        return false;
    }

    m_persons[ index.row() ][ Column( index.column() ) ] = value;
    emit dataChanged( index, index );

    return true;
}


QVariant PersonsModel1::headerData( int section, Qt::Orientation orientation, int role ) const {
    if( role != Qt::DisplayRole ) {
        return QVariant();
    }

    if( orientation == Qt::Vertical ) {
        return section;
    }

    switch( section ) {
    case SURNAME:
        return tr( "Фамилия" );
    case TEL1:
        return tr( "Телефон1" );
    case TEL2:
         return tr( "Телефон 2" );
    }

    return QVariant();
}
QVariant PersonsModel2::headerData( int section, Qt::Orientation orientation, int role ) const {
    if( role != Qt::DisplayRole ) {
        return QVariant();
    }

    if( orientation == Qt::Vertical ) {
        return section;
    }

    switch( section ) {
    case SURNAME:
        return tr( "Фамилия" );
    case ADDR:
        return tr( "Адрес" );
    case TEL1:
        return tr( "Телефон1" );
    }

    return QVariant();
}
Qt::ItemFlags PersonsModel1::flags( const QModelIndex& index ) const {
    Qt::ItemFlags flags = QAbstractTableModel::flags( index );
    if( index.isValid() ) {
        //if( index.column() == SURNAME ) {
            flags |= Qt::ItemIsEditable;
        //}
    }

    return flags;
}

Qt::ItemFlags PersonsModel2::flags( const QModelIndex& index ) const {
    Qt::ItemFlags flags = QAbstractTableModel::flags( index );
    if( index.isValid() ) {
       // if( index.column() == SURNAME ) {
            flags |= Qt::ItemIsEditable;
        //}
    }

    return flags;
}

QTextStream& operator<<(QTextStream& out,const PersonsModel1& A){
    for(const auto& pers: A.m_persons){
        out<<pers[PersonsModel1::SURNAME].toString()<<' ';
        out<<pers[PersonsModel1::TEL1].toString()<<' ';
        out<<pers[PersonsModel1::TEL2].toString()<<'\n';
    }
    return out;
}

QTextStream& operator<<(QTextStream& out,const PersonsModel2& A){
    for(const auto& pers: A.m_persons){
        out<<pers[PersonsModel2::SURNAME].toString()<<' ';
        out<<pers[PersonsModel2::ADDR].toString()<<' ';
        out<<pers[PersonsModel2::TEL1].toString()<<'\n';
    }
    return out;
}

void PersonsModel1::appendPersons(const QString& surname, const QString& tel1, const QString& tel2) {
    beginInsertRows(QModelIndex(), m_persons.count(), m_persons.count());
    PersonData person;
    person[ SURNAME ] = surname;
    person[ TEL1 ] = tel1;
    person[ TEL2 ] = tel2;
    m_persons.append( person );
    endInsertRows();
}

void PersonsModel2::appendPersons(const QString& surname, const QString& addr, const QString& tel1){
    beginInsertRows(QModelIndex(), m_persons.count(), m_persons.count());
    PersonData person;
    person[ SURNAME ] = surname;
    person[ ADDR ] = addr;
    person[ TEL1 ] = tel1;
    m_persons.append( person );
    endInsertRows();
}

void PersonsModel1::clear(){
    beginResetModel();
    m_persons.clear();
    endResetModel();
}

void PersonsModel2::clear(){
    beginResetModel();
    m_persons.clear();
    endResetModel();
}
