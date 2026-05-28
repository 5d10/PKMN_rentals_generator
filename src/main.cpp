#include "./randpkmn_generator.hpp"

std::mt19937_64 rnd_eng(std::chrono::system_clock::to_time_t(std::chrono::system_clock::now()));


bool contains_value(nlohmann::json list, std::string value)
{
	for (nlohmann::json::iterator i = list.begin(); i != list.end(); ++i)
	{
		if (*i == value)
			return (true);
	}
	return (false);
}

unsigned int find_value(nlohmann::json list, std::string value)
{
	for (unsigned int i = 0; i < list.size(); ++i)
	{
		if (list[i] == value)
			return (i);
	}
	return (list.size());
}

// ".../name.json" -> "./outputs/name_generated.txt"
std::string out_name(std::string in_name)
{	
	return ("./outputs" + in_name.substr(in_name.rfind('/'),
			in_name.rfind('.')) + "_generated.txt");
}

nlohmann::json get_random_role(nlohmann::json object)
{
	nlohmann::json::iterator ret = object.begin();
	if (object.size() != 1)
		std::advance(ret, (rnd_eng() % object.size()));
	return (*ret);
}

std::string get_one_random(nlohmann::json array)
{
	#ifdef DEBUG
		std::cout << "getting from " <<  array.dump(4) << std::endl;
	#endif
	if (array.size() == 1)
		return (array[0]);
	return (array[rnd_eng() % array.size()]);
}

void fill_moveset(nlohmann::json list, std::set<std::string>& moves)
{
	#ifdef DEBUG
		std::cout << "getting moves from " << list.dump() << std::endl;
	#endif
	std::string ret;
	unsigned int move_idx;
	std::string move_name;

	while (moves.size() < 4 && list.size())
	{
		move_idx = rnd_eng() % list.size();
		move_name = (list.begin()+move_idx)->template get<std::string>();
		if (move_name == "Sleep Talk" && !moves.contains("Rest"))
		{
			if (moves.size() <= 2)
			{
				moves.insert("Rest");
				moves.insert("Sleep Talk");
				list.erase(move_idx);
				list.erase(find_value(list, "Rest"));
			}
			else //No space to fit ResTalk
				list.erase(move_idx);
		}
		else if (move_name.find("Hidden Power") != std::string::npos)
		{
			moves.insert(move_name);
			unsigned int i = 0;
			while (i < list.size())
			{
				if ((list.begin()+i)->template get<std::string>().find("Hidden Power")
						!= std::string::npos)
					list.erase(i);
				else
					++i;
			}
		}
		else
		{
			moves.insert(move_name);
			list.erase(move_idx);
		}
	}

}

void print_stat_set(std::ofstream& output, const nlohmann::json& list, const int default_)
{
	static std::array<std::string, 6> stat_names = {"hp", "atk", "def", "spa", "spd", "spe"};
	#ifdef DEBUG
		std::cout << "getting stats from " << list.dump(4) << std::endl;
	#endif
	for (std::array<std::string, 6>::iterator stat = stat_names.begin(); stat != stat_names.end(); ++stat)
	{
		if (list.contains(*stat))
			output << list[*stat].template get<int>() << ' ' << *stat;
		else
			output << default_ << ' ' << *stat;

		if (*stat != "spe")
			output << " / ";
		else
			output << '\n';
	}
}

void erase_all_from(nlohmann::json& list, std::set<std::string> set)
{
	unsigned int i = 0;
	while (i < list.size())
	{
		if (set.contains(*(list.begin()+i)))
			list.erase(list.begin()+i);
		else
			++i;
	}
}

/*I'd like for it to be able to be given a specific species and only generate that one*/
int main(int argc, char** argv)
{
	std::string item;

	if (argc != 2) {
		std::cerr << "Pass only one JSON" << std::endl;
		return (1); }

	std::ifstream input(argv[1]);
	nlohmann::json data = nlohmann::json::parse(input);

	std::ofstream output(out_name(argv[1]));
	nlohmann::json role;
	for (nlohmann::json::iterator species = data.begin();
			species != data.end(); ++species)
	{
		#ifdef DEBUG
			std::cout << species->dump(4) << std::endl;
		#endif
		output << species.key();

		role = get_random_role((*species)["roles"]);
		#ifdef DEBUG
			std::cout << "ROLE" << role.dump(4) << std::endl;
		#endif
		if (!role["items"].is_null() && role["items"].size())
		{
			item = get_one_random(role["items"]);
			output << " @ " << item;
		}
 		output << '\n';

		output << "Ability: " << get_one_random(role["abilities"]) << '\n'
			<< "Level: " << (*species)["level"] << '\n';

		if (!role["teraTypes"].is_null()/*not sure this will work*/)
			output << "Tera Type: " << get_one_random(role["teraTypes"]) << '\n';

		output << "EVs: ";
		print_stat_set(output, role["evs"], 85);
		output << "IVs: ";
		print_stat_set(output, role["ivs"], 31);

		output << "Hardy Nature" << '\n';

		//##Move selection##
		std::set<std::string> moves;

		if (contains_value(role["moves"], "Trick"))
		{
			if (trick_items.contains(item))
				moves.insert("Trick");
			role["moves"].erase(find_value(role["moves"], "Trick"));
		}
		if (!moves.contains("Trick") && choice_items.contains(item))
		{
			erase_all_from(role["moves"], setup_moves);
			if (4-moves.size() < role["moves"].size())
				erase_all_from(role["moves"], defensive_moves);
		}

		if (item == "Light Clay")
		{
#ifdef DEBUG
			std::cout << "\tLight Clay detected on " << species.key() << '\n';
#endif
			size_t i = 0;
			while (i < role["moves"].size())
			{
#ifdef DEBUG
				std::cout << "\t\tChecking " << role["moves"][i] << '\n';
#endif
				if (light_clay_moves.contains(role["moves"][i]))
				{
#ifdef DEBUG
					std::cout << "\t\t\tEnforcing " << role["moves"][i] << '\n';
#endif
					moves.insert(role["moves"][i]);
					role["moves"].erase(i);
				}
				else
					++i;
			}
		}
		else
			erase_all_from(role["moves"], light_clay_moves);

		fill_moveset(role["moves"], moves);

		if (moves.size() < 4 && species.key() != "Ditto" && species.key() != "Unown")
			std::cout << "WARNING: " << species.key() << " has less than 4 moves!\n";
		for (std::set<std::string>::iterator i = moves.begin(); i != moves.end(); ++i)
			output << " - " << *(i) << '\n';
		output << '\n';
	}
}
