#include "api_session.h"

bool ApiSession::isAuthenticated() const noexcept
{
    return m_environment.isValid() && !m_reorderToken.isEmpty();
}

const ApiEnvironment& ApiSession::environment() const noexcept
{
    return m_environment;
}

QString ApiSession::reorderToken() const
{
    return m_reorderToken;
}

QString ApiSession::logifySessionToken() const
{
    return m_logifySessionToken;
}

QString ApiSession::logifyIdToken() const
{
    return m_logifyIdToken;
}

void ApiSession::setAuthenticated(const ApiEnvironment& environment,
                                  const QString& reorderToken,
                                  const QString& logifySessionToken,
                                  const QString& logifyIdToken)
{
    clear();
    m_environment = environment;
    m_reorderToken = reorderToken;
    m_logifySessionToken = logifySessionToken;
    m_logifyIdToken = logifyIdToken;
}

void ApiSession::clear()
{
    m_environment = {};
    m_reorderToken.fill(QChar('\0'));
    m_logifySessionToken.fill(QChar('\0'));
    m_logifyIdToken.fill(QChar('\0'));
    m_reorderToken.clear();
    m_logifySessionToken.clear();
    m_logifyIdToken.clear();
}
