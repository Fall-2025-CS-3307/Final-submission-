#include "authmanager.h"
#include <QCryptographicHash>
#include <QRegularExpression>
#include <QDebug>
#include <QRandomGenerator>

/**
 * @brief Constructs the AuthManager.
 *
 * Initializes the database and session managers. Implements singleton pattern.
 */
AuthManager::AuthManager()
    : authenticated(false)
    , currentUserId(-1)
    , dbManager(DatabaseManager::getInstance())
    , sessionManager(SessionManager::getInstance())
{
    if (!dbManager.initialize()) {
        qDebug() << "Failed to initialize database";
    }
}

/**
 * @brief Destructor for AuthManager.
 */
AuthManager::~AuthManager() {}

/**
 * @brief Returns the singleton instance of AuthManager.
 * @return Reference to the singleton AuthManager instance.
 */
AuthManager& AuthManager::getInstance() {
    static AuthManager instance;
    return instance;
}

/**
 * @brief Validates the format of an email address.
 * @param email The email address to validate.
 * @return True if email format is valid, false otherwise.
 */
bool AuthManager::validateEmail(const QString& email) {
    QRegularExpression emailRegex("\\b[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\\.[A-Za-z]{2,4}\\b");
    return emailRegex.match(email).hasMatch();
}

/**
 * @brief Validates the strength of a password.
 *
 * Must be at least 8 characters long and include a number.
 * @param password The password to validate.
 * @return True if password is strong, false otherwise.
 */
bool AuthManager::validatePassword(const QString& password) {
    return password.length() >= 8 && password.contains(QRegularExpression("[0-9]"));
}

/**
 * @brief Hashes a password with a random salt.
 * @param password Plaintext password to hash.
 * @return Combined hash and salt as a QString.
 */
QString AuthManager::hashPassword(const QString& password) {
    QByteArray salt = QCryptographicHash::hash(
                          QByteArray::number(QRandomGenerator::global()->generate64()),
                          QCryptographicHash::Sha256
                          ).toHex();

    QByteArray hashedPassword = QCryptographicHash::hash(
                                    (password + salt).toUtf8(),
                                    QCryptographicHash::Sha256
                                    ).toHex();

    return QString(hashedPassword + salt);
}

/**
 * @brief Verifies a password against a stored hashed value.
 * @param password Input plaintext password.
 * @param hashedPassword Stored hash (including salt).
 * @return True if password is correct, false otherwise.
 */
bool AuthManager::verifyPassword(const QString& password, const QString& hashedPassword) {
    QByteArray salt = hashedPassword.mid(64).toUtf8();

    QByteArray computedHash = QCryptographicHash::hash(
                                  (password + QString(salt)).toUtf8(),
                                  QCryptographicHash::Sha256
                                  ).toHex();

    return computedHash == hashedPassword.left(64);
}

/**
 * @brief Registers a new user after validation.
 * @param email User's email.
 * @param username Desired username.
 * @param password Desired password.
 * @return True if registration is successful.
 */
bool AuthManager::registerUser(const QString& email, const QString& username, const QString& password) {
    if (!validateEmail(email)) {
        emit registrationFailed("Invalid email format");
        return false;
    }

    if (!validatePassword(password)) {
        emit registrationFailed("Password must be at least 8 characters long and contain at least one number");
        return false;
    }

    if (dbManager.userExists(email, username)) {
        emit registrationFailed("Email or username already exists");
        return false;
    }

    QString hashedPassword = hashPassword(password);
    User user(email, username, hashedPassword);

    if (dbManager.addUser(user)) {
        emit registrationSuccess();
        return true;
    } else {
        emit registrationFailed("Failed to create user");
        return false;
    }
}

/**
 * @brief Logs in a user with credentials.
 * @param email User's email.
 * @param password Plaintext password.
 * @return True if login is successful.
 */
bool AuthManager::login(const QString& email, const QString& password) {
    qDebug() << "Attempting login for email:" << email;

    User user = dbManager.getUserByEmail(email);

    if (user.getEmail().isEmpty()) {
        qDebug() << "Login failed: User not found with email:" << email;
        emit loginFailed("Invalid email or password");
        return false;
    }

    if (user.isSuspended()) {
        qDebug() << "Login failed: Account is suspended for email:" << email;
        emit loginError("This account has been suspended. Please contact an administrator.");
        return false;
    }

    if (verifyPassword(password, user.getHashedPassword())) {
        authenticated = true;
        currentUser = user;
        currentUserEmail = user.getEmail();
        currentUserUsername = user.getUsername();
        currentUserId = dbManager.getUserIdByEmail(email);

        currentSessionToken = sessionManager.createSession(user.getEmail());

        qDebug() << "Login successful for user:" << email
                 << "ID:" << currentUserId
                 << "Admin:" << user.isAdmin();

        emit loginSuccess();
        return true;
    }

    qDebug() << "Login failed: Invalid password for email:" << email;
    emit loginFailed("Invalid email or password");
    return false;
}

/**
 * @brief Logs out the current user and clears session.
 */
void AuthManager::logout() {
    if (!currentSessionToken.isEmpty()) {
        sessionManager.invalidateSession(currentSessionToken);
    }

    authenticated = false;
    currentUserEmail.clear();
    currentUserUsername.clear();
    currentSessionToken.clear();
    currentUserId = -1;

    qDebug() << "User logged out";
    emit logoutSuccess();
}

/**
 * @brief Checks if a user is currently authenticated.
 * @return True if authenticated and session is valid.
 */
bool AuthManager::isAuthenticated() const {
    if (!authenticated || currentSessionToken.isEmpty() || currentUserId == -1) {
        return false;
    }

    return sessionManager.validateSession(currentSessionToken);
}

/**
 * @brief Gets the currently authenticated user's email.
 * @return Email as QString.
 */
QString AuthManager::getCurrentUserEmail() const {
    return currentUserEmail;
}

/**
 * @brief Gets the currently authenticated user's username.
 * @return Username as QString.
 */
QString AuthManager::getCurrentUserUsername() const {
    return currentUserUsername;
}

/**
 * @brief Gets the current session token.
 * @return Session token as QString.
 */
QString AuthManager::getCurrentSessionToken() const {
    return currentSessionToken;
}

/**
 * @brief Sets the current session token (e.g. when restoring session).
 * @param token The session token to validate and restore.
 */
void AuthManager::setSessionToken(const QString& token) {
    if (sessionManager.validateSession(token)) {
        currentSessionToken = token;
        authenticated = true;

        QString email = sessionManager.getUserIdFromToken(token);
        User user = dbManager.getUserByEmail(email);

        currentUserEmail = user.getEmail();
        currentUserUsername = user.getUsername();
        currentUserId = dbManager.getUserIdByEmail(email);

        qDebug() << "Session restored - User ID:" << currentUserId;
    }
}

/**
 * @brief Gets the current user's ID.
 * @return User ID, or -1 if not authenticated.
 */
int AuthManager::getCurrentUserId() const {
    if (!authenticated || currentUserId == -1) {
        qDebug() << "User not authenticated or invalid ID";
        return -1;
    }

    qDebug() << "Current user ID:" << currentUserId;
    return currentUserId;
}
