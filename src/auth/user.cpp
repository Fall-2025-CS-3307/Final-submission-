#include "user.h"

/**
 * @brief Default constructor for User.
 * Initializes all fields to default values.
 */
User::User() : email(""), username(""), hashedPassword(""), admin(false), suspended(false) {}

/**
 * @brief Parameterized constructor for User.
 * @param email User's email address.
 * @param username User's username.
 * @param hashedPassword The hashed password.
 * @param isAdmin True if the user is an admin.
 * @param isSuspended True if the user is suspended.
 */
User::User(const QString& email, const QString& username, const QString& hashedPassword, bool isAdmin, bool isSuspended)
    : email(email), username(username), hashedPassword(hashedPassword), admin(isAdmin), suspended(isSuspended) {}

/**
 * @brief Gets the user's email.
 * @return QString Email address.
 */
QString User::getEmail() const {
    return email;
}

/**
 * @brief Gets the user's username.
 * @return QString Username.
 */
QString User::getUsername() const {
    return username;
}

/**
 * @brief Gets the user's hashed password.
 * @return QString Hashed password.
 */
QString User::getHashedPassword() const {
    return hashedPassword;
}

/**
 * @brief Checks if the user is an admin.
 * @return True if admin, false otherwise.
 */
bool User::isAdmin() const {
    return admin;
}

/**
 * @brief Checks if the user is suspended.
 * @return True if suspended, false otherwise.
 */
bool User::isSuspended() const {
    return suspended;
}

/**
 * @brief Sets the user's email.
 * @param email The email to set.
 */
void User::setEmail(const QString& email) {
    this->email = email;
}

/**
 * @brief Sets the user's username.
 * @param username The username to set.
 */
void User::setUsername(const QString& username) {
    this->username = username;
}

/**
 * @brief Sets the user's hashed password.
 * @param hashedPassword The new hashed password.
 */
void User::setHashedPassword(const QString& hashedPassword) {
    this->hashedPassword = hashedPassword;
}

/**
 * @brief Sets the admin status of the user.
 * @param isAdmin True to make user admin.
 */
void User::setAdmin(bool isAdmin) {
    this->admin = isAdmin;
}

/**
 * @brief Sets the suspended status of the user.
 * @param isSuspended True to suspend the user.
 */
void User::setSuspended(bool isSuspended) {
    this->suspended = isSuspended;
}
