/*  smplayer, GUI front-end for mplayer.
    Copyright (C) 2006-2026 Ricardo Villalba <ricardo@smplayer.info>

    This program is free software; you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation; either version 2 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program; if not, write to the Free Software
    Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
*/


#ifndef UPDATE_CHECKER_H
#define UPDATE_CHECKER_H

#include <QWidget>
#include <QUrl>

class QNetworkAccessManager;
class QNetworkReply;
class UpdateCheckerData;

class UpdateChecker : public QObject {
	Q_OBJECT

public:
	UpdateChecker(QWidget * parent, UpdateCheckerData * data);
	~UpdateChecker();

	void check();

protected slots:
	void gotReply();
	void gotReplyFromUserRequest();
	void reportNewVersionAvailable(const QString &);
	void reportNoNewVersionFound(const QString &);
	void reportError(int, QString);

signals:
	void newVersionFound(const QString & new_version);
	void noNewVersionFound(const QString & version);
	void errorOcurred(int error_number, QString error_str);

protected:
	// Sends a GET request to url. When the request finishes, the slot is called.
	// "slot" must be given with the SLOT() macro. Redirections are followed
	// manually (up to redirects_left times), so it works with any version of Qt.
	void sendRequest(const QUrl & url, const char * slot, int redirects_left = 5);
	// Returns true if the reply was a redirection and a new request has been
	// sent (in that case the reply has been scheduled for deletion).
	bool followRedirect(QNetworkReply * reply);

	void saveVersion(QString v);
	static QString formattedVersion(const QString & version);
	static QString parseVersion(const QByteArray & data, const QString & name);

	QNetworkAccessManager * net_manager;
	UpdateCheckerData * d;

	QUrl check_url;
	QByteArray user_agent;
};

#endif

