#ifndef PROJECTTASK_H
#define PROJECTTASK_H

#include <QString>
#include <QDate>

class ProjectTask
{
public:
    ProjectTask();
    ProjectTask(const QString& projectName, const QString& taskDescription,
                const QString& executor, const QString& supervisor,
                const QDate& issueDate, const QDate& deadline);

    QString projectName() const;
    QString taskDescription() const;
    QString executor() const;
    QString supervisor() const;
    QDate issueDate() const;
    QDate deadline() const;

    void setProjectName(const QString& name);
    void setTaskDescription(const QString& desc);
    void setExecutor(const QString& exec);
    void setSupervisor(const QString& superv);
    void setIssueDate(const QDate& date);
    void setDeadline(const QDate& date);

    QString toString() const;
    bool isDueInNextMonth() const;

private:
    QString m_projectName;
    QString m_taskDescription;
    QString m_executor;
    QString m_supervisor;
    QDate m_issueDate;
    QDate m_deadline;
};

#endif // PROJECTTASK_H
