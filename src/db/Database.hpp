#pragma once

#include <QObject>
#include <QSqlDatabase>
#include <QString>

class Database : public QObject
{
    Q_OBJECT
public:
    explicit Database(QObject *parent = nullptr);

    bool open();
    void close();
    QSqlDatabase connection() const;
    static QString databasePath();

private:
    bool migrate();
    bool seedDemoData();
    QString connectionName_;
};
