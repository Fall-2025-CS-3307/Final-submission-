/**
 * @file protectedpage.cpp
 * @brief Implements the ProtectedPage class for access-controlled pages.
 */

#include "protectedpage.h"
#include <QShowEvent>

/**
 * @brief Constructs a ProtectedPage with optional parent widget.
 * @param parent The parent QWidget.
 */

ProtectedPage::ProtectedPage(QWidget *parent)
    : QWidget(parent)
    , authManager(AuthManager::getInstance())
{
}

/**
 * @brief Checks whether the user is authenticated.
 * @return True if the user is authenticated, false otherwise.
 *         Emits accessDenied() if not authenticated.
 */
bool ProtectedPage::checkAccess()
{
    if (!authManager.isAuthenticated()) {
        emit accessDenied();
        return false;
    }
    return true;
}

/**
 * @brief Handles the show event and checks user access.
 * @param event The QShowEvent to process.
 */
void ProtectedPage::showEvent(QShowEvent* event)
{
    if (!checkAccess()) {
        event->ignore();
        return;
    }
    QWidget::showEvent(event);
}
