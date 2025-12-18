/**
 * @class User
 * @brief Represents a user in the system.
 *
 * The User class stores user-specific data including email, username,
 * hashed password, and user roles like admin or suspended status.
 *
 * @author Shazli
 */

#ifndef USER_H
#define USER_H

#include <QString>

class User {
    /**
     * @brief Constructs a User with specified parameters.
     * @param email User's email address.
     * @param username Display name for the user.
     * @param hashedPassword The hashed password string.
     * @param isAdmin Indicates if the user has admin rights.
     * @param isSuspended Indicates if the user is suspended.
     */
public:
    /**
     * @brief Constructs a default User object.
     */
    User();
    /**
     * @brief Constructs a User with specified parameters.
     * @param email User's email address.
     * @param username Display name for the user.
     * @param hashedPassword The hashed password string.
     * @param isAdmin Indicates if the user has admin rights.
     * @param isSuspended Indicates if the user is suspended.
     */
    User(const QString& email, const QString& username, const QString& hashedPassword, bool isAdmin = false, bool isSuspended = false);
    /**
     * @brief Gets the user's email address.
     * @return QString representing the email.
     */
    QString getEmail() const;
    QString getUsername() const;
    QString getHashedPassword() const;
    bool isAdmin() const;
    bool isSuspended() const;
    
    void setEmail(const QString& email);
    void setUsername(const QString& username);
    void setHashedPassword(const QString& hashedPassword);
    void setAdmin(bool isAdmin);
    void setSuspended(bool isSuspended);
    
private:
    QString email;
    QString username;
    QString hashedPassword;
    bool admin;
    bool suspended;
};

#endif // USER_H 
