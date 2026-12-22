#pragma once

#include <QObject>
#include <QString>
#include <QStringList>
#include <QVariantList>
#include <QVariantMap>

class Database;
class Session;
class PrefsStore;
class RemoteApi;

class AuthService : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString lastError READ lastError NOTIFY lastErrorChanged)
    Q_PROPERTY(QString infoMessage READ infoMessage NOTIFY infoMessageChanged)
    Q_PROPERTY(QString myAvatarUrl READ myAvatarUrl NOTIFY avatarChanged)
    Q_PROPERTY(QString draftRole READ draftRole WRITE setDraftRole NOTIFY draftChanged)
    Q_PROPERTY(QString draftFirstName READ draftFirstName WRITE setDraftFirstName NOTIFY draftChanged)
    Q_PROPERTY(QString draftLastName READ draftLastName WRITE setDraftLastName NOTIFY draftChanged)
    Q_PROPERTY(QString draftCity READ draftCity WRITE setDraftCity NOTIFY draftChanged)
    Q_PROPERTY(QString draftInvite READ draftInvite WRITE setDraftInvite NOTIFY draftChanged)
    Q_PROPERTY(QString draftClassName READ draftClassName NOTIFY draftChanged)
    Q_PROPERTY(QString draftSchoolName READ draftSchoolName WRITE setDraftSchoolName NOTIFY draftChanged)
    Q_PROPERTY(QString draftContactValue READ draftContactValue NOTIFY draftChanged)
    Q_PROPERTY(QString proofFileName READ proofFileName NOTIFY draftChanged)
    Q_PROPERTY(bool teacherApproved READ teacherApproved NOTIFY draftChanged)
    Q_PROPERTY(bool codeSent READ codeSent NOTIFY draftChanged)
    Q_PROPERTY(QString lastDevCode READ lastDevCode NOTIFY infoMessageChanged)
    Q_PROPERTY(QString callPhone READ callPhone NOTIFY draftChanged)
    Q_PROPERTY(QString callPhoneAlt READ callPhoneAlt NOTIFY draftChanged)
    Q_PROPERTY(bool callConfirmed READ callConfirmed NOTIFY draftChanged)

public:
    AuthService(Database *db, Session *session, PrefsStore *prefs, QObject *parent = nullptr);
    void setRemote(RemoteApi *remote) { remote_ = remote; }

    QString lastError() const { return lastError_; }
    QString infoMessage() const { return infoMessage_; }
    QString myAvatarUrl() const;
    QString draftRole() const { return draftRole_; }
    QString draftFirstName() const { return draftFirst_; }
    QString draftLastName() const { return draftLast_; }
    QString draftCity() const { return draftCity_; }
    QString draftInvite() const { return draftInvite_; }
    QString draftClassName() const { return draftClassName_; }
    QString draftSchoolName() const { return draftSchoolName_; }
    QString draftContactValue() const { return draftContactValue_; }
    QString proofFileName() const { return proofFileName_; }
    bool teacherApproved() const { return teacherApproved_; }
    bool codeSent() const { return codeSent_; }
    QString lastDevCode() const { return lastDevCode_; }
    QString callPhone() const { return callPhone_; }
    QString callPhoneAlt() const { return callPhoneAlt_; }
    bool callConfirmed() const { return callConfirmed_; }

    void setDraftRole(const QString &v);
    void setDraftFirstName(const QString &v);
    void setDraftLastName(const QString &v);
    void setDraftCity(const QString &v);
    void setDraftInvite(const QString &v);
    void setDraftSchoolName(const QString &v);

    Q_INVOKABLE bool login(const QString &login, const QString &password, bool remember = true);
    Q_INVOKABLE void logout();
    Q_INVOKABLE bool restoreSession();
    Q_INVOKABLE bool changePassword(const QString &currentPassword, const QString &newPassword,
                                    const QString &repeatPassword);
    Q_INVOKABLE bool setNewPassword(const QString &newPassword, const QString &repeatPassword);
    Q_INVOKABLE bool savePasswordDraft(const QString &password, const QString &repeat);
    Q_INVOKABLE bool applySchool(const QString &city, const QString &inviteCode);
    Q_INVOKABLE bool applyWork(const QString &city, const QString &school);
    Q_INVOKABLE QString formatInvite(const QString &raw) const;
    Q_INVOKABLE QStringList citySuggestions(const QString &query, int limit = 5) const;
    Q_INVOKABLE QStringList schoolSuggestions(const QString &city, const QString &query, int limit = 6) const;
    Q_INVOKABLE void setProofPath(const QString &path);
    Q_INVOKABLE bool submitTeacherProof();
    Q_INVOKABLE bool checkTeacherProofStatus();
    Q_INVOKABLE bool sendRegistrationCode(const QString &contact);
    Q_INVOKABLE bool sendReport(const QString &targetPublicId, const QString &reason, const QString &details);
    Q_INVOKABLE bool sendSupport(const QString &message);
    Q_INVOKABLE bool pollPhoneCall();
    Q_INVOKABLE bool completeRegistration(const QString &code);
    Q_INVOKABLE bool registerWithPassword(const QString &password, const QString &repeat);
    Q_INVOKABLE QVariantList searchUsers(const QString &query, int limit = 20, bool byNickname = true);
    Q_INVOKABLE int addContactByAddress(const QString &address, const QString &alias);
    Q_INVOKABLE bool addContactByPublicId(const QString &publicId);
    Q_INVOKABLE bool deleteAccount();
    Q_INVOKABLE void setInactiveDeleteMonths(int months);
    Q_INVOKABLE void rememberSearchUser(int targetUserId);
    Q_INVOKABLE QVariantList searchHistory(int limit = 20);
    Q_INVOKABLE void clearSearchHistory();
    Q_INVOKABLE QVariantList listAccounts(int limit = 100);
    Q_INVOKABLE bool updateStatusText(const QString &status);
    Q_INVOKABLE QVariantMap myProfile() const;
    Q_INVOKABLE bool updateMyProfile(const QString &firstName, const QString &lastName,
                                     const QString &nickname, const QString &contact,
                                     const QString &status);
    Q_INVOKABLE bool setMyAvatar(const QString &sourceUrl);
    Q_INVOKABLE bool clearMyAvatar();
    Q_INVOKABLE void syncSelfPrivacy();
    Q_INVOKABLE QVariantMap accountCard() const;
    Q_INVOKABLE bool acceptTerms();
    bool pullRemote();

signals:
    void lastErrorChanged();
    void infoMessageChanged();
    void avatarChanged();
    void draftChanged();
    void loginSucceeded();
    void loginFailed(const QString &reason);
    void registered();

private:
    void setError(const QString &error);
    void setInfo(const QString &info);
    bool removeIfInactive(int userId);
    void clearDraftIdentity();
    QString makePublicId(const QString &role);
    QString makeNickname(const QString &first, const QString &last, const QString &publicId);
    QString normalizeInvite(const QString &raw) const;
    QString detectContact(const QString &value) const;
    QString normalizeVerifyCode(const QString &raw) const;
    bool createUserFromDraft();
    void rememberSession();
    void dropSessionToken();

    Database *db_ = nullptr;
    Session *session_ = nullptr;
    PrefsStore *prefs_ = nullptr;
    RemoteApi *remote_ = nullptr;
    int liveRev_ = -1;
    bool pulling_ = false;
    QString lastError_;
    QString infoMessage_;
    QString draftRole_ = QStringLiteral("student");
    QString draftFirst_;
    QString draftLast_;
    QString draftPassword_;
    QString draftCity_;
    QString draftInvite_;
    QString draftClassName_;
    QString draftSchoolName_;
    QString draftContactType_;
    QString draftContactValue_;
    QString proofPath_;
    QString proofFileName_;
    QString proofAppId_;
    bool proofRemote_ = false;
    bool teacherApproved_ = false;
    bool codeSent_ = false;
    bool serverCode_ = false;
    bool callConfirmed_ = false;
    QString lastDevCode_;
    QString pendingCode_;
    QString callPhone_;
    QString callPhoneAlt_;
};
