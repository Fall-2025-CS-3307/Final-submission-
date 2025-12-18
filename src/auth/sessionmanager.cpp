#include "sessionmanager.h"
#include <QCryptographicHash>
#include <QUuid>
#include <QDebug>

/**
 * @brief Constructs the SessionManager.
 *
 * Private constructor used in the singleton pattern.
 */
SessionManager::SessionManager() {}

/**
 * @brief Destructor for SessionManager.
 */
SessionManager::~SessionManager() {}

/**
 * @brief Gets the singleton instance of the SessionManager.
 * @return A reference to the single SessionManager instance.
 */
SessionManager& SessionManager::getInstance() {
    static SessionManager instance;
    return instance;
}

/**
 * @brief Creates a new session for the given user ID.
 *
 * Generates a unique token and stores it with an expiration time.
 *
 * @param userId The ID of the user creating the session.
 * @return The generated session token.
 */
QString SessionManager::createSession(const QString& userId) {
    // Generate a unique token
    QString token = QUuid::createUuid().toString(QUuid::WithoutBraces);

    // Create session with expiration time
    Session session;
    session.userId = userId;
    session.expirationTime = QDateTime::currentDateTime().addSecs(SESSION_DURATION_HOURS * 3600);

    // Store session
    activeSessions[token] = session;

    return token;
}

/**
 * @brief Validates a session token.
 *
 * Checks if the token exists and is not expired.
 * Expired tokens are removed from the session store.
 *
 * @param token The session token to validate.
 * @return True if the session is valid; false otherwise.
 */
bool SessionManager::validateSession(const QString& token) {
    if (!activeSessions.contains(token)) {
        return false;
    }

    Session& session = activeSessions[token];

    // Check if session has expired
    if (QDateTime::currentDateTime() > session.expirationTime) {
        activeSessions.remove(token);
        return false;
    }

    return true;
}

/**
 * @brief Invalidates (removes) a session token.
 *
 * @param token The session token to invalidate.
 */
void SessionManager::invalidateSession(const QString& token) {
    activeSessions.remove(token);
}

/**
 * @brief Retrieves the user ID associated with a session token.
 *
 * @param token The session token to look up.
 * @return The user ID if the token exists, or an empty QString otherwise.
 */
QString SessionManager::getUserIdFromToken(const QString& token) {
    if (activeSessions.contains(token)) {
        return activeSessions[token].userId;
    }
    return QString();
}
