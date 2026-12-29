#ifndef CHANNEL_HPP
#define CHANNEL_HPP

#include <string>
#include <vector>
#include <algorithm>
#include <ctime>

class Client;
class Server;

class Channel
{
	private:
		struct Topic {
			std::time_t	setAt;
			std::string	topic;
			std::string setter;
			bool		locked;
		};
		struct Mode {
			bool	invite_only;
			bool	pass_protected;
			bool	user_limit;
			bool	topic_rest;
		};

		std::string	_name;
		size_t		_lim_max;
		std::string	_pass;
	
		std::vector<Client*> _members;
		std::vector<Client*> _admins;
		std::vector<Client*> _invited;
		//bool _invite_only;
		Topic	_topic;
		Mode	_mode;

		Channel();
		Channel(const Channel &other);
		Channel &operator=(const Channel &other);
		time_t	_created_at;
	public:
		Channel(const std::string &name);
		~Channel();
		const std::vector<Client*> &get_members() const;
		const std::string &get_name() const;
		const std::string &get_topic() const;
		size_t get_limit() const;
		//bool is_topic_locked() const;
		void set_topic(const std::string &topic);
		bool is_member(Client *client) const;
		bool is_admin(Client *client) const;
		bool is_invited(Client *client) const;
		void add_member(Client *client);
		void add_admin(Client *client);
		void remove_admin(Client *client);
		void remove_member(Client *client);
		size_t member_count() const;
		bool is_empty() const;
		void broadcast_msg(Server &server, const std::string &msg, Client *except);
		std::string names_list() const;
		void set_topic_setter(const std::string& name, time_t time);
		
		// MODE related
		bool is_invite_only() const;
		bool is_pass_protected() const;
		void set_invite_only(bool state);
		bool is_topic_restricted() const;	
		void set_topic_restricted(bool state);	
		
		// TOPIC
		const std::string& get_topic_setter() const;
		const time_t& get_topic_setat() const;
		const time_t& get_created_at() const;
		
		// PASS
		std::string get_pass() const;
		void set_pass(const std::string &pass, bool state);

		Client *find_client_by_nick(const std::string nick);;
	};
	
	


#endif
