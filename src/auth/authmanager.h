#ifndef AUTHMANAGER_H
#define AUTHMANAGER_H

#include <QString>
#include <QObject>
#include "../database/databasemanager.h"
#include "sessionmanager.h"
#include "user.h"
/**
 * @class AuthManager
 * @brief Manages authentication and session handling.
 *
 * Handles login, registration, logout, session tracking, and user identity checks.
 * Implements singleton pattern and communicates with the database and session managers.
 */
class AuthManager : public QObject {
    Q_OBJECT

public:
    /**
     * @brief Returns the singleton instance of AuthManager.
     * @return Reference to AuthManager instance.
     */
    static AuthManager& getInstance();

    /**
     * @brief Registers a new user.
     * @param email User email.
     * @param username Display name.
     * @param password Plaintext password.
     * @return True if registration successful.
     */
    bool registerUser(const QString& email, const QString& username, const QString& password);

    /**
     * @brief Logs in a user with provided credentials.
     * @param email Email input.
     * @param password Plaintext password input.
     * @return True if login is successful.
     */
    bool login(const QString& email, const QString& password);

    /**
     * @brief Logs out the current user and clears session.
     */
    void logout();

    /**
     * @brief Checks if a user is currently authenticated.
     * @return True if user is authenticated.
     */
    bool isAuthenticated() const;

    /**
     * @brief Gets the email of the current user.
     * @return User email.
     */
    QString getCurrentUserEmail() const;

    /**
     * @brief Gets the username of the current user.
     * @return User display name.
     */
    QString getCurrentUserUsername() const;

    /**
     * @brief Gets the session token of the current session.
     * @return Session token string.
     */
    QString getCurrentSessionToken() const;

    /**
     * @brief Sets a new session token.
     * @param token New session token.
     */
    void setSessionToken(const QString& token);

    /**
     * @brief Returns the ID of the currently authenticated user.
     * @return User ID (int).
     */
    int getCurrentUserId() const;

signals:
    /**
     * @brief Emitted when login is successful.
     */
    void loginSuccess();

    /**
     * @brief Emitted when login fails due to input validation or DB error.
     * @param message Error message to show user.
     */
    void loginError(const QString& message);

    /**
     * @brief Emitted when login fails due to invalid credentials.
     * @param message Feedback message.
     */
    void loginFailed(const QString& message);

    /**
     * @brief Emitted when registration is successful.
     */
    void registrationSuccess();

    /**
     * @brief Emitted when registration fails.
     * @param message Error message.
     */
    void registrationFailed(const QString& message);

    /**
     * @brief Emitted when user logs out successfully.
     */
    void logoutSuccess();

private:
    /**
     * @brief Private constructor for singleton pattern.
     */
    AuthManager();
    ~AuthManager(); ///< Destructor for cleanup (must match .cpp definition)


    /**
     * @brief Validates the format of an email address.
     * @param email Email to validate.
     * @return True if valid.
     */
    bool validateEmail(const QString& email);

    /**
     * @brief Validates password requirements.
     * @param password Password string.
     * @return True if valid.
     */
    bool validatePassword(const QString& password);

    /**
     * @brief Hashes a password using a secure algorithm.
     * @param password Plaintext password.
     * @return Hashed password.
     */
    QString hashPassword(const QString& password);

    /**
     * @brief Verifies a password against a stored hash.
     * @param password Plaintext password.
     * @param hashedPassword Stored hash.
     * @return True if password matches.
     */
    bool verifyPassword(const QString& password, const QString& hashedPassword);

    // Member variables
    bool authenticated;
    QString currentUserEmail;
    QString currentUserUsername;
    QString currentSessionToken;
    int currentUserId;
    User currentUser;

    DatabaseManager& dbManager;
    SessionManager& sessionManager;
};


#endif // AUTHMANAGER_H
