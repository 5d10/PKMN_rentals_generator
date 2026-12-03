This tool is meant to generate rentals from a given database of possible sets, speciffically Showdown's randbats.
# Features
The result will still need manual checking, but at least it should get the following right:
* Pokémon with Trick will have something worth Tricking.
* Mons stuck with a Choice item will not have status moves other than Baton Pass.
	* If the Pokémon has been decided to have a choice item and could have Trick, it is forced to have it.
	* Assault Vest is handled along Choice items. Check manunally for Assault Vest combos.	
* Light Clay will have at least one move to match it.
* This requires for any move of that kind to be listed as an available one for the role.
* A Pokémon will not have more than one Hidden Power move.
* Sleep Talk will never appear without Rest.
* Warns if a Pokémon generated has less than 4 moves
		(And is not Unown or Ditto)
* Natures are neutral.
* EVs default to 85.
* IVs default to 31.

These are features that I'd like to add:
* If a Mon has a boosting Berry, then something to ensure its activation should be enforced if such possibility exists.
		(Example: Give it Endure if it is a possible move)
* If a Pokémon has Chesto Berry, enforce Rest as well if it is a possible move.
* Mons with weather-dependent abilities should have the setting move if possible.
* Have Endure and Substitute be mutually exclusive.
* Generate just one species by passing it's name as an argument.

Note that I do no currently plan to develop this tool further.

# Building and usage

Note: Windows users may need to do this through Cygwin.

You may need to install nlohmann::json as it dependes on it. Just use `make` on the root. The executable should also appear there.

Its only argument is the path to the desired databse as a JSON, with the format described below (or just grab one from the smogon link).
The input can be anywhere, but I suggest putting the database on the folder with the same name for order's sake.
The output file will appea in "./output".

I have not bothered to do any input checking since this tool is for personal use, if you feed it a	malformed input it will probably break.

Link to one of the databases: https://www.smogon.com/articles/randbats-guide-gen8. You may edit the link for other formats. I'm not affiliated with Smogon.

## Expected JSON input
```
root (object)
	[One key per species]
		"level" (number)
		"abilities" (array) (repeated later)
		"items" (array) (repeated later)
		"roles" (object)
			[each possible role has its name]
				"abilities" (array)
				"items" (array)
				"teraTypes" (array)
				"moves" (array) (can be more than 4)
				"evs:" (object)
					(may contain keys for each stat, lowercase)
				"ivs:" (object)
					(may contain keys for each stat, lowercase)
 	"evs:" (object)
 		(same as before)
```

## Showdown Format
```
{Species} @ {item}
Ability: {ability}
Level: {level}
Tera Type: {tera type}
EVs: {amount} {stat} / {amount} {stat} ...
IVs: {amount} {stat} / {amount} {stat} ... //defaults to 31
{nature} Nature
 - {Move 1}
 - {Move 2}
 - {Move 3}
 - {Move 4}
 ```


