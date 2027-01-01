/*
    This file is part of the KDE libraries
    SPDX-FileCopyrightText: 2027 Méven Car <meven@kde.org>

    SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include <KBookmarkManager>
#include <KBookmarkMenu>

#include <QMenu>
#include <QPointer>
#include <QTemporaryDir>
#include <QTest>

class KBookmarkMenuTest : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void testMenuDestroyedBeforeTheBookmarkMenu();
};

void KBookmarkMenuTest::testMenuDestroyedBeforeTheBookmarkMenu()
{
    // The menu that shows the bookmarks can be destroyed first, as a KActionMenu destroys its
    // own menu, and the bookmark menu is destroyed later without touching it.
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    KBookmarkManager manager(dir.filePath(QStringLiteral("bookmarks.xml")));
    QPointer<QMenu> menu = new QMenu;
    auto *bookmarkMenu = new KBookmarkMenu(&manager, nullptr, menu);

    delete menu;
    QVERIFY(menu.isNull());
    delete bookmarkMenu;
}

QTEST_MAIN(KBookmarkMenuTest)

#include "kbookmarkmenutest.moc"
