This program is meant to generate rentals from a given database of possible sets,
	speciffically Showdown's randbats.
The result will still need manual checking, but at least it should get the following right
	·Pokémon with Trick will have something worth Tricking.
	·Mons stuck with a Choice item will not have status moves
		other than Baton Pass.
		!·Assault Vest is handled along Choice items. Check for Assault Vest+BP combos.
	·Light Clay will have at least one move to match it.
		·This requires for any move of that kind to be listed as an available for the role.
	·A Mon will not have more than one Hidden Power move.
	·Sleep Talk will never appear without Rest.
	·Warns if a Mon generated has less than 4 moves
		(And is not Unown or Ditto)

These are features that I'd like to add
	·If a Mon has a boosting Berry, then something to ensure its activation
		should be enforced if such possibility exists.
		(Example: Give it Endure if it is a possible move)
	·If a Mon has Chesto Berry, enforce Rest as well if it is a possible move.
	·Mons with weather-dependent abilities should have the setting move if possible.
	·Have Endure and Sub be mutually exclusive.


Executable should be on "root" of project, and the output in "./output".
The input can be anywhere, but I suggest putting the database on the folder with
	the same name for order's sake.

I have not bothered to do any checking since this tool is for me, if you feed it a
	malformed input it will probably break*/
https://www.smogon.com/articles/randbats-guide-gen8
	Natures are neutral
	EVs default to 85

##JSON input##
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


##Showdown Format##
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


