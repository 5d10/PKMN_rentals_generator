#ifndef MAIN_HPP
# define MAIN_HPP

# include <nlohmann/json.hpp>
# include <iostream>
# include <fstream>
# include <random>
# include <set>
# include <iterator>

const std::set<std::string> choice_items = 
{
	"Choice Band",
	"Choice Specs",
	"Choice Scarf",
	"Assault Vest"
};

const std::set<std::string> setup_moves = 
{
	"Swords Dance",
	"Calm Mind",
	"Iron Defense",
	"Amnesia",
	"Bulk Up",
	"Dragon Dance",
	"Curse",
	"Nasty Plot",
	"Coaching",
};

const std::set<std::string> defensive_moves = 
{
	//"Baton Pass", //I think it's fine on a Choiced mon
	"Rest",
	"Sleep Talk",
	"Protect",
	"Substitute",
	"Wish",
	"Recover",
	"Slack Off",
	"Roost",
	"Heal Bell",
	"Toxic",
	"Thunder Wave",
	"Hypnosis",
	"Aromatherapy",
	"Helping Hand",
	"Rage Powder",
	"Follow Me",
	"Wide Guard",
	"Quick Guard",
	"Strength Sap",
	"Life Dew",
	"Poison Gas",
	"Spikes",
	"Stealth Rock",
	"Toxic Spikes",
	"Encore",
	"Taunt"

};

const std::set<std::string> trick_items = 
{
	"Choice Band",
	"Choice Specs",
	"Choice Scarf",
	"Black Sludge",
	"Toxic Orb",
	"Sticky Barb",
	"Flame Orb",
	"Iron Ball",
	"Lagging Tail",
	"Full Incense"
};

const std::set<std::string> light_clay_moves = 
{
	"Light Screen",
	"Reflect",
	"Aurora Veil"
};

#endif
