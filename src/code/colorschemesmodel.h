#pragma once
#include <QObject>
#include <memory>
#include <QAbstractListModel>
#include <QtQmlIntegration/qqmlintegration.h>
#include <QtQml>
#include <QtQml/qqmlparserstatus.h>
#include <QQmlEngine>

#include <KSyntaxHighlighting/Repository>
#include <KSyntaxHighlighting/Theme>

/**
 * @brief Lists the syntax-highlighting themes available from KSyntaxHighlighting.
 *
 * Each row exposes the theme name and representative foreground, background,
 * highlight, and accent colors for previews. The list is populated after the
 * QML component is complete.
 */
class ColorSchemesModel : public QAbstractListModel, public QQmlParserStatus
{
    Q_INTERFACES(QQmlParserStatus)
    Q_OBJECT
    QML_ELEMENT
    
public:

    enum Role
    {
        Name,
        Foreground,
        Background,
        Highlight,
        Color3,
        Color4,
        Color5
    };


    ColorSchemesModel(QObject * parent = nullptr);

    // QQmlParserStatus interface
public:
    void classBegin() override final;
    void componentComplete() override final;

private:
    std::unique_ptr<KSyntaxHighlighting::Repository> m_repository;
    QVector<KSyntaxHighlighting::Theme>  m_list;
    void setList();

    // QAbstractItemModel interface
public:
    int rowCount(const QModelIndex &parent) const override final;
    QVariant data(const QModelIndex &index, int role) const override final;
    QHash<int, QByteArray> roleNames() const override final;
};

