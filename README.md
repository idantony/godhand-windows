# God Hand — Windows Source Port / Windows 源码移植

[English](#english) · [简体中文](#简体中文)

## English

An unfinished native Windows source port of the original PS2 game. The project
recovers readable original behavior and replaces platform services, following
the OpenGOAL approach. The standalone program loads the user's own game data;
it does not ship a PS2 emulator or use a gameplay remake.

**The Windows build renders the opening fight and accepts controller input.**
The native Windows renderer also shows the R605 and R704 introductions.

[Build and run](#build-and-run) · [Verification notes](docs/PROGRESS.md)

**Enemies now share the original rules for attack choice and recovery.**
The two waiting-animation tables each have 125 entries and 38 distinct
targets. The shared selector preserves when to draw a random number,
when to draw a second one and when the held weapon overrides the result.
Two other tables control stun and recovery. The player's item search
and pickup prompt also share an eligibility check.

A hit now checks the attacker's current weapon before playing a second
blade sound. Tests cover both strikes of a combo without changing the
enemy's room or spawn number. Some child actions still stop at their
original calls. Full encounters remain under test.

**Enemies use the original front-hit selector.**
The 127 entries in the original table lead to 15 branches. Some pick a
motion at random, others use a fixed one. A weapon still in hand can
override the result after the draw. The port checks the issued motion
again when recovery leads to another attack. Two weapon types now share
attachment, drop and pickup code while retaining their own landing sounds.
Guard entry and exit read two separate tables. A dropped weapon no
longer counts as equipped when deciding how to counterattack.
Branches that require an unsupported child action still stop there.
This covers the selector. Full encounters remain under test.

**A prop hit now carries through to the landing.**
The reaction, sound and impact use the same record of the hit, even after
the prop disappears. Four original tables select the two motions, speed
and landing behavior. Their 117 indices form 13 distinct combinations of
branch targets. This checks the selection logic. Full gameplay with every
enemy still needs verification.

**Breakable props and enemy rewards now use the original owners.**
An impact from a broken prop can finish a transformed enemy. The hit
uses the prop's damage, the current sequence and the original cooldown
before deciding whether to double the damage. Heavy enemies now offer
the item already selected at initialization. The item follows the same
owner until collection or release. A separate check activates the
paired rooftop breaks and the waves that follow.

An ordinary input replay matched 44,222 recorded player, enemy and
event states over 6,070 ticks. A separate hidden, muted Windows run
completed 850 ticks. These checks cover the opening, and full game
progression remains unverified.

**Enemies share the original approach, pickup and knockdown logic.**
The walking table maps 125 entries to 25 routines. The native dispatcher
handles 121 entries across 23 routines. The remaining four need a sound
call or a linked actor. Picking up a dropped weapon keeps the same object.
A follow-up kick after the weapon drops can interrupt the landing without
rolling for another drop.

**Hit reactions now follow the active animation and original dispatch tables.**
Player attacks, transformed attacks and scenery impacts share the recovery
rules. An interrupted get-up can keep playing after a failed counter roll.
An expired guard restores the lost HP without drawing for a counter.
The damage and movement code use the same motion and sequence pairs.
Tests interrupt the transition, resume it and check both HP and the next
random draw.

**Wall impacts and landings use the original four animation tables.**
The current enemy type, impact side and recovery phase select the motion
and sequence. This fixes a lookup that used another enemy's animation.
A muted Windows test matched all 3,440 recorded CPU states and presented
all 110 selected ticks around the impact. The test skipped drawing 2,427
other ticks. A subsequent hit now accounts for both the original damage
and the extra HP lost on impact.

**Follow-up hits now recognize an active rear reaction or grab.**
An enemy can keep a grab in progress after taking a hit. A lethal hit
instead follows the original knockdown table. The same timing check
governs double damage during attacks and grabs.

**The charge uses the original facing flag on both sides.** Its motion,
attack volume and effects run through one path. A hit on a stunned enemy
can launch it even when the damage stays at the base amount. An expired
damage cooldown can also allow a doubled hit to launch an enemy. Further
hits during a grounded reaction reuse the original ground dispatch.
A separate Windows QA replay matched all 6,050 CPU state records and
presented 916 scene frames, including all 180 ticks selected around the
charge and later hits. It skipped 4,967 draws outside those intervals.
The mirrored guard now works on the other input sequence. Motion,
damage and three sound banks share the ordinary wait rows. Each sound
request is checked against its original sequence record. Nine damage paths now share the
same HP and damage counters. A hit from broken scenery can follow a wall
impact even if the enemy was already at zero HP.

Five opening input sequences completed 6,050 CPU ticks each. A muted
Windows QA run of the sequence with a death and retry matched all 6,050
CPU state records and 14 scene-exit audio polls. It presented 1,061 scene
frames, including all 230 selected ticks around the guard and scenery
impacts. It skipped 4,821 draws. These checks cover part of the opening
fight and compare the two native builds.

**Enemy setup reads the original behavior and attack power tables.**
The six behavior choices use the active enemy type after a model exchange.
The same choices govern hit reactions. Fixed damage multipliers stay fixed
when the difficulty changes. A muted Windows replay matched 2,856 CPU state
samples and presented all 160 selected ticks covering consecutive strikes and
a counter.

**Unarmed enemies now share damage and landing rules.**
A new strike can have a different power from the previous hit. The game
checks the current balance, charges once and uses the remaining HP when
a heavy landing ends or its ground marker fires. A hidden, muted Windows
replay matched 3,100 CPU state samples. It presented all 205 ticks in the
two selected combat intervals and skipped drawing 1,992 ticks elsewhere.
Other input sequences still stop on an unsupported attack or object hit.
This replay checked game state and presentation, without comparing pixels
or audio.

**Standing hits now use shared reaction and wall checks.**
Eight paths now consult the original tables to choose a standing reaction
and decide whether to check for a wall. Combat tests cover light and
critical hits, knockdowns and retries during animation changes. Other
attacks and counter paths still need work.

**The opening fight now handles a launch, a body collision and hits from breaking scenery.**
In a native CPU replay, a critical strike dealt 20 damage. The launched
enemy hit another fighter, slammed into a wall and took damage from a
breaking plank. A follow-up at zero HP now launches the enemy into a wall
before the death animation. In a separate replay, a 10-point collision
took the last 4 HP. Both CPU runs reached tick 2,280. A hidden, muted
Windows test build matched the CPU run on input, player state, position,
room and RNG samples for 2,280 ticks. It drew the impact sequence and
skipped drawing three intervals outside it. An earlier run with drawing
enabled throughout matched the first 2,235 ticks before the test timed out.
These checks did not compare pixels or audio.
Airborne and zero-HP reactions share native action handlers selected by
two tables in the user's game data.

**The pause menu now supports a round trip to the map.** Pause, results
and door saves share one child manager. The normal map shows the current
chapter and location. Back restores the previous selection and Start
resumes combat. A Windows replay matched the CPU build on 12 fields over
2,100 updates, with 991 scene frames presented. A separate replay opened
the first unlocked photo. One transition reads all 24 photo records.
**The pause menu also opens Roulette.** The original 28-row table drives
the list of spare techniques. Pickups, the equipment screen and combat
read the same ownership bits and ten equipped slots. A Windows replay
opened the empty spare list, returned and resumed combat. It matched
12 CPU fields over 2,100 updates with 991 presented frames. A separate
native test exchanged technique 1 for 12 on a populated save and passed
that same save to the combat wheel. Technique 1 stayed owned, while
12 replaced it on the wheel. This checks selection through wheel creation.
Other submenus and some combat actions still need work.

**Combat selection now uses the two original Roulette dispatch tables.**
The 31 command indices lead to 19 actions. The native checks use registered
enemies in R100 and R103 to test selection with a close, distant or absent
target. Four melee actions share the player update and attack parameters.
For commands 5 and 17 the checks use the original player model and attack
volumes, with test callbacks for animation and camera services. They verify
two units of stock on first contact and no second charge on retry. Complete
enemy reactions and Windows gameplay for every command remain unverified.

**Five enemy types now share the original unarmed attack selection.**
Distance and Heat determine which strikes can be drawn. Only type 216 draws
again at long range. Its normal and alternate trails were checked on an
enemy created from the R500 data. [The comparison tool](docs/EVIDENCE_TOOLS.md)
checks ordered events across resource packs. Live combat in each pack
still needs separate verification.

**Eight MD2 attacks share a single motion table.** Selection, interruption
and trail creation follow the animation and sequence that were actually issued.
Native tests cover drawing and expiry for all six trails in R100 and R105.
MD0 motion, hits and sound also use a shared attack lookup. An unarmed MD4
enemy hit again while down can resume its reaction without regaining health
or counting twice, even outside R101.

**Enemy movement and unarmed attacks follow the active enemy type.**
Five types share a strike selector. A separate stride selector follows
the current model even after an exchange. Each actor still uses its own
animation and sound data. Three assisted checkpoint replays in R500, R501
and R701 matched the preceding test build across 66,198 state records.

**Turning now uses the two original direction tables.** The 127 selectors
resolve to 19 pairs of handlers. The AI, motion and return paths share
the lookup. Tests check both directions against the original resource
loads and confirm that exchanging table entries changes the chosen turns.
Registration and equipment checks still apply to each actor.

A hidden, muted Windows replay using scripted controller inputs matched
the CPU replay on 12 fields for 6,070 updates. Windows presented 1,206
frames and skipped 4,697 draws. The CPU trace recorded a sixth defeat
at tick 5,837 and zero player HP at tick 5,978. These checks cover part
of the opening fight. A complete playthrough and all six trails in live
combat still need verification.

**Enemy deaths and scenery use a shared item lottery.** Each caller keeps
its original final choice rules. Retrying item creation after four continues
keeps both the selected item and the random stream. Standing death
animations now use the original 117-entry table with ten distinct targets.

**The same rear response now serves ordinary attacks and forced recovery.**
The original 113-entry and 118-entry tables select five and three distinct
targets. Two attack paths now share the initial decision. The common
recovery routine preserves caller-specific facing checks and random draws.
The optional attachment check at 27DD00 remains unresolved.

**Enemy follow-up choices use the original 122-entry dispatch table.**
The selector preserves the order of cancellation checks and random draws.
Ordinary registered melee attacks carry the issued motion and sequence
through completion, so a change in difficulty cannot select a different
row when the enemy finishes the attack.
Repeated strikes now cover a guard that refunds the latest hit.

**Two more opening attacks now carry through to enemy recovery.**
Native CPU replays tested a launch and a wall slam at two input timings
each. The enemy got up and acted again on all four runs. Two diagnostic
runs forced an airborne escape and checked the subsequent turn and attack.
The Windows startup check covered rendering and mute settings only.

**A full-health Stage 1 boss fight now leads to the casino in an assisted CPU test.**
Separate punch and kick runs depleted all 1,000 boss HP. Both replenished the player's HP.
After the fight the player walked to a Video Poker table, played one
hand and returned to the lobby. A second route checked a two-page conversation. [Finishing hits](docs/PROGRESS.md#r104-finishes) ·
[Lobby and cards](docs/PROGRESS.md#casino) ·
[Simultaneous hits on Windows](docs/PROGRESS.md#r104-trades)

**Loading a save, fighting the first boss and retrying after defeat now work
in a tested Windows run.** The test used keyboard input and normal health.
The boss fight continued for 100 player updates after the retry.
[R104 combat check and limits](docs/PROGRESS.md#r104-retry)

**The starting four-hit chain now works after a Windows save and reload.**
A separate CPU test opened the skill chest in combat and checked the gold
reward for a duplicate. [Test setup and results](docs/PROGRESS.md#r104-equipped)

**A fresh start reached the credits and returned to the opening fight.**
A native CPU test crossed all eight stages without loading a checkpoint.
It used scripted controls and combat assists. Continuous Windows rendering
and a normal playthrough remain unverified.
[Route and limits](docs/PROGRESS.md#fresh-start)

**The Windows build now runs slot machines and Chihuahua Race alongside
Blackjack and Video Poker.** Assisted runs paid out slot and race winnings and
returned control to the player. CPU tests also covered both slot halls,
a ticket award and two consecutive races.
[Casino checks and known limits](docs/PROGRESS.md#casino)

**An assisted run now connects Stage 4 to the ending.** A native CPU run
covered 82,019 updates from R400 through the credits and back to R100.
In a separate Windows test, gameplay state matched the CPU run for
9,518 updates through the final fights and into the credits. Sound timing
still differs. [Route and test limits](docs/PROGRESS.md#late-route)

**An assisted run reached the credits and returned to Stage 1.** Starting
at R501, the native CPU test ran through Stages 5–8 without another
checkpoint load. It used scripted movement, gate items, enemy defeats
and reduced boss HP. A fresh Windows process loaded a separate clear
save. Normal play from start to finish remains unverified.
[Route, graphics and save tests](docs/PROGRESS.md#stage8-finish)

**Windows reached Stage 8 in assisted testing.** Three checkpoint runs
covered the Stage 7 arenas, gate and results. Tests supplied the gate
cards and boss defeats. The game opened the gate and advanced to R802.
[Route and verification limits](docs/PROGRESS.md#stage8-entry)

**Windows reached Stage 7 in an assisted test.** Three checkpoint runs
covered the Stage 6 reinforcements, the bridge and the transition into
R700. The test marked the Stage 6 boss defeated after the intro.
[Recorded gameplay, rendering and sound checks](docs/PROGRESS.md#stage7-entry)

**Windows reached Stage 6 in an assisted run.** From the Stage 5 boss room,
the game played the victory scene, results, interludes and map transition.
The test removed the boss after he spawned. Winning this fight through
ordinary play is still unverified.
[Route, checkpoints and audio timing](docs/PROGRESS.md#stage6-entry)

**Windows reached Stage 5 and completed the cannon battle with test assists.**
Separate replays covered the map, both hostage outcomes and the route onto
the ship. The test supplied aim and fire inputs. The game registered 15 hits
from 16 shots and awarded 2,500 gold. The test then cleared the four deck
enemies to reach R503. Sound queue timing still differs.
[Stage 5 results, assists and limits](docs/PROGRESS.md#stage5-ship)

**Windows reached the Stage 4 results from the factory entrance.**
An assisted run triggered the factory escape and finished the R401 boss
with a punch at 1 HP. All 9,306 sampled gameplay states matched the CPU
replay. Sound queue timing still differed.
[Factory route, capture limits and test assists](docs/PROGRESS.md#stage4-factory)

**Windows reached Stage 4 through the Stage 3 results and map.**
An assisted replay defeated the R302 boss, played both transition scenes
and entered R400. All 10,172 recorded gameplay samples matched the CPU
run. The test lowered the boss to 1 HP. Sound queue timing still differed.
[Route, screenshots checked and limits](docs/PROGRESS.md#stage4-entry)

**Windows now shows the ship battle and the falling mast in R301.**
The assisted replay landed all 15 cannon hits. All 27,022 gameplay samples
matched the CPU run. Sound queues drained at different times. A separate
CPU test lost the encounter and restarted it from Retry.
[Results and test conditions](docs/PROGRESS.md#stage3-mast)

**Windows now shows the Stage 3 street key, the open door and the R303 boss fight.**
The boss landed a hit that took the player from 100 HP to 72. A separate CPU
replay used assisted positioning and reduced enemy HP to defeat the boss,
collect the next key and enter R304. Full-health combat remains unverified.
[Route, graphics and audio limitations](docs/PROGRESS.md#stage3-keys)

**An assisted Windows replay collected all three R101 cards and entered the
R104 boss fight.** A separate CPU run continued from the R102 fight through
the R103 rematch, all four arena waves and the Stage 1 results into Stage 2.
The CPU test lowered the R104 boss to 1 HP. [Test conditions and remaining gaps](docs/PROGRESS.md#rematch-and-cards)

**The player defeated two R102 enemies without health or position edits.**
A separate assisted Windows run finished the two final fights with 10
and 20 hits, wrote a clear save and returned to R100. Across 14,368
consecutive updates, recorded game state matched the CPU replay.
Some selected frames lost sight of the fight during scripted repositioning.
[Combat checks and limits](docs/PROGRESS.md#extended-fights)

**Two assisted Windows runs reached the ending, saved and returned to R100.**
In R801 the test lowered the boss to 6 or 9 HP. Player attacks dealt the last
two or three hits. Direct3D and the CPU replay agreed on every recorded game
state across 4,226 and 6,826 updates respectively. The tests drew selected
intervals. A separate 2,450-update run drew continuously, loaded a copy of
the clear save from the title menu and reached combat in the opening room.

These runs used shortcuts. Completing the game from New Game without assists
remains open. [Test conditions and results](docs/PROGRESS.md#windows-clear-reload)

<details>
<summary>Earlier test results and their limits</summary>

**An assisted CPU replay now carries a full-health R700 boss fight through the ending.**
Starting at R200, the test defeated EM76 from 2,500 HP, wrote a clear
save and returned to R100. It used scripted input, positioning, player
protection, encounter assists, lower HP for other enemies and a credits
shortcut. Ordinary completion remains unverified.
[Route and save checks](docs/PROGRESS.md#campaign-em76)

**An assisted run defeated the R700 boss from his original 2,500 HP.**
The final strike dealt 20 damage at tick 42,438. The boss completed his
death animation and the CPU replay entered R702. Windows and CPU state
matched from tick 719 through 42,964. The hidden Windows run drew selected
windows of the fight. The test used scripted input, positioning and player
protection. Ordinary play through this fight is still unverified.
[Boss combat and limitations](docs/PROGRESS.md#tower-combat)

**Two assisted CPU replays kept both R700 towers at their original 200 HP
and recovered from a trap death.** Both runs started at R200, reached the
ending and returned to R100. Their game state matched for 73,500 ticks.
The R700 boss still had a 1 HP assist. A separate Windows test rendered
the retry menu, the resumed fight and the lift interaction. Ordinary play
through the campaign remains unverified.
[Trap and retry](docs/PROGRESS.md#tower-retry) · [Tower encounter](docs/PROGRESS.md#tower-exit) · [Route checks](docs/PROGRESS.md#native-flags) · [Boss openings](docs/PROGRESS.md#boss-openings) · [Combat and Windows checks](docs/PROGRESS.md#reinforcements) · [Cannon](docs/PROGRESS.md#cannon) · [Gondola](docs/PROGRESS.md#gondola)

**One assisted New Game run reached the ending, wrote a clear save
and returned to R100.** A separate Windows graphics run on the same
revision loaded the new clear save. The long test ran without graphics.
It used player protection, lower enemy HP, positioning and skips.
It marked 344 room placement rows as defeated in advance. Ordinary play
through the campaign is still unverified.
[Campaign, save and graphics evidence](docs/PROGRESS.md#campaign-clear)

### Earlier builds

**An assisted New Game now reaches Stage 2 without a starting save.**
The player defeated six enemies in R102, both twins in R103 and the
R104 boss. The boss chose its own attack. Tests protected the player,
lowered enemy HP, skipped supporting waves and supplied gate cards.
A separate Windows graphics run reached Stage 2 and captured R200.
[Stage 1 route, controls and limits](docs/PROGRESS.md#new-game-stage-two)

**An assisted run now ends both final fights with player attacks, plays
the ending and credits, writes a clear save and returns to R100.** Three
Windows CPU runs followed the same 86 room and menu visits. The test
harness protected the player, positioned attacks, lowered enemy HP and
skipped other encounters. An extra attempt stopped on a hit during an R806 move change.
Graphics presentation was off. Earlier New Game
runs reached the twins in R103. On a recent build the player died in R102
when we replayed the same inputs.
[Final fights, save checks and remaining work](docs/PROGRESS.md#final-fights)

**The Stage 5 and 6 bosses can now die from a player attack and hand
control back to the room scripts.** In separate Windows CPU tests we set
each boss to 1 HP, used Square, let the exit scene finish and reached
the results room. Three longer assisted runs skipped those scenes with
Start and returned to R100 after saving. These runs used shortcuts,
including a final battle skip, with graphics presentation disabled.
Ordinary New Game is verified through the twins in R103.
[What the tests cover](docs/PROGRESS.md#late-boss-exits)

**An assisted Stage 1 run defeated both twins and the R104 boss, then
entered Stage 2.** The test started at a checkpoint, protected the player
and lowered enemy HP. The game's combat code handled the finishing blows.
Three separate Windows CPU runs reached the credits, saved and returned to
R100 with other fights skipped, including the final battle. These tests ran
without graphics presentation. Ordinary New Game is verified through R103.
[Combat, saves and remaining gaps](docs/PROGRESS.md#chapter1-defeats)

**Stage 2 now ends with all three R202 opponents in the arena.**
The Windows CPU test defeated both escorts, then the leader, and
reached the results screen. Reversing the first two defeats also
worked. Three assisted runs followed the route through the credits,
saved and returned to R100. They used 1 HP targets, positioning,
scripted attacks and skips in other rooms. They did not display
graphics. Ordinary New Game is still verified through the R103 twins.
[Combat, saves and remaining gaps](docs/PROGRESS.md#stage2-trio)

**The Stage 2 leader can grab the player, and the player can break free.**
After a retry, the same grab led to a 23 HP loss, a lethal throw with
a test health adjustment, or an escape followed by a fresh punch.
The leader can also be interrupted mid-attack. These Windows CPU tests
used a shortcut and isolated the leader. Both assisted credits routes
still returned to R100. Ordinary New Game remains verified through
the R103 twin fight. Graphics were not presented in these runs.
[Combat checks and remaining gaps](docs/PROGRESS.md#stage2-hold)

**Two assisted runs now defeat the Stage 2 leader and return to R100 after the credits.**
The Windows CPU tests followed the three-enemy fight in R203, operated
the stone and lever puzzle in R206, then played the R202 intro, landed
a lethal punch and finished the exit event. Both routes used 1 HP
enemies for these kills, omitted the R202 escorts and skipped other fights.
They ran without graphics presentation. Ordinary New Game remains verified
through the R103 twin fight.
[Combat, route and test limits](docs/PROGRESS.md#stage2-contact)

**Stage 3 runs its first room with enemies and objects in an assisted Windows test.**
After the Stage 2 results and map transitions, R300 ran 1,442 consecutive
game updates. A direct room test ran 898 updates. Both used private test
controls without graphics presentation. The unassisted New Game record
remains the R103 twin fight.
[Routes, assists and remaining work](docs/PROGRESS.md#stage3-updates)

**Stage 2 development tests reached the R204 bomb fight and R205 loading.**
One assisted run played the R204 introduction and lit the bombs. Another
skipped that encounter and the R201 machinery to test the exit into R205.
An ordinary build loaded an isolated development save into the R104 intro.
[Routes, assists and remaining limits](docs/PROGRESS.md#stage2-branches)

**New Game without assists reached the R103 twin fight.**
Two Windows CPU runs from New Game on `83489db6` reached tick 49,928
without a memory card or continues. The player had 31 HP, and the two
bosses had 376 and 352 HP. This route uses the corrected stun tables.
A muted Direct3D 11 replay matched the recorded states. Fifteen selected
frames were checked. Some knockdown views have camera occlusion.
[Eight defeats and the twin handoff](docs/PROGRESS.md#r103-eight-twins)

**Six enemies defeated in R102 and six more in R103 without a continue.**
Two Windows CPU replays from New Game on `1ace940b` reached both
reinforcements with 1 HP. This route uses the corrected stun tables.
The earlier R101 results below belong to older builds. The new runs
end before the next hit and cover game logic only.
[Combat results and verification limits](docs/PROGRESS.md#r103-six-no-continue)

**Wave three cleared. All three fourth-wave enemies landed and pursued the player.**
Two Windows CPU runs from New Game on `036a6119` reached the same
partner response with 1 HP, two keycards and no continues. The fourth
fight, third keycard and gate still need verification. These CPU runs do
not verify the rendered scene or live audio.
[Third-wave results and fourth-wave pursuit](docs/PROGRESS.md#r101-wave-three)

**Cleared wave two and reached all eight enemies in wave three.** Two
Windows CPU replays from New Game on `2747f475` reached different attacks
after all eight enemies landed. The player retained two keycards and 7 HP
without a continue. The fight and graphical verification remain unfinished.
[Wave two and the next encounter](docs/PROGRESS.md#r101-wave-two)

**Cleared the first R101 side arena wave.** Two Windows CPU replays
from New Game on `558891fd` defeated all three enemies without a continue.
The second wave arrived with the player at 7 HP and two keycards. Both
runs stopped at tick 65,870 on the incoming heavy enemy's voice cue.
[First-wave evidence](docs/PROGRESS.md#r101-wave-one)

**Entered the R101 side arena with two keycards.** On `1dcab74f`, two
Windows CPU replays from New Game reached the same three enemies with
1 HP and no continues. Both stopped at tick 64,453 as one enemy switched
from pursuit to a paired attack. The third card and the main gate remain ahead.
[Side arena evidence](docs/PROGRESS.md#r101-side-arena)

**Both R101 keycards collected.** Two Windows CPU replays on `5bce1db6`
used the same inputs from New Game without a memory card or continues.
The second card entered the inventory at tick 62,793 with 1 HP left.
Both runs stopped at tick 62,886 when the newly spawned demon started
to retreat.
[Card pickup and transformation](docs/PROGRESS.md#r101-cards)

**Earlier return to R101 after the twins.** Two Windows CPU replays from New Game
on `04d17a61` reached the upper room without a memory card. At tick
62,146 the first upstairs opponent left the roster. Gene escaped the
keycard carrier's grab and still had 29 HP and one keycard. At that
point the carrier still held the second card. The two input sequences
reached different unfinished combat branches.
[Upper room checks](docs/PROGRESS.md#r101-upper)

**R103 twin fight from New Game.** Two Windows CPU replays on `fe0d8c0f`
reached tick 54,450 without a memory card. The arena script confirmed
both defeats at tick 54,335 and opened the return exit at tick 54,411.
Gene had 3 HP and 1,900 G. Two longer runs returned to
R102 at tick 54,642 and reached tick 54,804 with control restored.
These CPU runs checked game state and audio timing. The latest
graphics check on this route is described below.
[Battle and exit checks](docs/PROGRESS.md#twin-exit)

**R103 on Direct3D 11.** A muted Windows replay reached tick 51,458 on
`78740e1f`. The captured frames show the shockwave, the bosses colliding
and the wall impact. Two CPU runs on `7da4cb0e` continued to tick 51,904.
Both bosses were still fighting at 388 and 295 HP. The player had 1 HP.
[What each run verified](docs/PROGRESS.md#twin-kicks)

**R103 follow-up attacks.** Two Windows CPU runs on `78740e1f` reached
tick 51,458 with both bosses still fighting. The shockwave hit one boss,
who struck the other before hitting the wall. After the follow-up attacks
the bosses had 412 and 331 HP and the player had 1 HP.
[Replay details](docs/PROGRESS.md#twin-contact)

**Earlier R103 route.** Two runs on `2e39535e` reproduced
a shared shockwave and wall impact after eight defeats. At tick 51,254
the player had 10 HP and the two opponents had 472 and 371 HP.
Both were still fighting. [Replay details](docs/PROGRESS.md#twin-wall)

**From New Game through eight R103 arena defeats.** The Windows CPU
and muted Direct3D 11 replays on `b98c8081` cleared R105, selected Continue in R002 and
opened the R102 gate after six defeats. In R103, six of the eight
starting opponents and both reinforcements left the fight. The player
collected two healing items and 500 in cash. Two opponents remain,
each at 621 HP. The player has 10 HP. The graphical replay presented
49,954 scene frames and 90 movie frames.
The rest of the fight and persistent save/load remain unverified.
[Replay scope and remaining work](docs/PROGRESS.md#opening-replay)

**R101 keycard and enemy transformation.** A continuous Direct3D 11 replay
shows the keycard pickup and two reinforcements reacting to the same hit.
A longer Windows CPU run followed the transformation, a ranged attack
and a second enemy's recovery. The street fight is unfinished.
[Evidence and remaining issues](docs/PROGRESS.md#r101-street-transform)

**R102 gate and R103 opening.** A continuous Direct3D 11 replay on
`b1c5c810` shows the street gate opening and two fighters coming through.
A separate CPU replay on `9db48c9b` carried 3 HP and 5,400 G into the
arena and defeated two of the eight starting fighters. The
[replay notes](docs/PROGRESS.md#standing-gate-arena) describe the
remaining wall rendering problem and the limits of each test.

**R102 on Direct3D 11.** A continuous muted run on `b0e5e1be` reached
the 2,000 G pickup after six removals. A separate CPU run on `80e3cd32`
continued through two counters and a parry from the next opponent.
The gate stayed closed. The [replay notes](docs/PROGRESS.md#r102-street-armed)
show where each recording ends and which visual defects remain.

**R102 transformation and pickup.** A CPU run on `b0e5e1be` reached six
removals from New Game. Gene picked up 2,000 G and finished the recorded
route with 3 HP and 5,100 G. The transformation added a combatant, so
the room counted five defeats and the gate stayed closed. A separate
graphics comparison corrected a stretched impact effect. See the
[replay boundaries](docs/PROGRESS.md#r102-street-six).

**R102 combat on Windows.** A muted Direct3D 11 replay on `d51e34d0`
started from New Game and presented the fight through the fourth enemy's
removal. A separate CPU replay on `0f83b611` reached the fifth removal
and recovered from 1 to 21 HP. One transformation reduced the room's
net count to four. The exit is still closed. See the
[verification results and visual issues](docs/PROGRESS.md#r102-street-five).

**R102 street combat from New Game.** On `ed5f6a27`, the CPU replay cleared
R105, selected Continue on the save map and entered R102 with 1 HP and
2,700 G. Two opponents left the fight. A new enemy appeared as the
second opponent fell, recovered in midair and struck back. Gene still
had 1 HP at tick 41,460. The room credited one net defeat. The exit
remains closed on this route.

A separate Direct3D 11 run on `2c707624` reached the street entrance.
That run ended before combat. See the
[replay results](docs/PROGRESS.md#r102-transform) for both routes.
Earlier results below refer to their own builds.

**R103 after the player collision fix, revision `3b16262a`.** The old
inputs led to a fatal hit at tick 46,829. Two new CPU replays from New
Game defeated all eight opponents before the bosses, without a memory
card or a retry. On one route Gene entered the boss fight with 1 HP and
reduced the first boss to 582 HP. On the other he picked up a healing
item at tick 48,781, recovering from 1 to 31 HP. At tick 49,280 he was
back at 1 HP and the bosses had 594 and 618 HP. All 16,023 inputs and
66 sound waits matched on that route. The fight and the rendered replay
still need verification on this revision. Longer runs below refer to
the older builds shown.

**Windows returns to R101 from New Game.** A muted Direct3D 11 replay
on `262f24da` started without a memory card, cleared the R103 arena,
crossed back into R102 and selected Continue on the map. At tick 54,371
Gene was in R101 with 9 HP and 3,700 G. Windows presented 54,214 scene
frames and 90 movie frames. All 22,144 shared updates and 92 sound
waits matched the CPU reference. The verifier checked 109 captured
presentations. Some R103 combat frames show overlapping images and a
second, faint HUD. The cause and visual fidelity still need review.
Recheck a paired recording with
`python tools/verify-r100-device-case.py --cpu <cpu> --device <gpu> --output <new-report>`.

**Four opponents defeated on returning to R101.** A CPU replay on
`b93da9cc` started a new game without a memory card. Four opponents reached
zero HP at ticks 54,282, 54,460, 55,485 and 55,691 and left the active
roster. Gene began releasing the God Hand at tick 56,421. At the recording
limit of 56,483 ticks, he had 9 HP and 4,100 G. Two opponents remained.
The card holder had 232 of 322 HP. The graphics replay above ends earlier.
The card drop and pickup remain unverified.

**New Game clears the R103 arena and unlocks the return door.** The CPU
replay on `2429dd0f` defeated all ten opponents, including both optional
reinforcements. The room script confirmed the two boss defeats at ticks
52,035 and 52,675, then enabled the return door at 52,751. Gene had
9 HP and 3,700 G at tick 53,037. The run consumed all 19,780 controller
inputs without loading a save or retrying. This recording ends in R103.
Check the recording with `python tools/verify-r105-battle.py <case> --r103-clear`.

**Both bosses take damage in a continuous New Game run.** On `85bd9528`,
the CPU replay hit both twins at tick 48,778. At tick 49,708 their HP
was 481 and 523. Gene had 1 HP and 2,900 G after a 200 G pickup at
49,330. The run used all 16,451 controller inputs. Both bosses were
still fighting when the recording ended. Check the full trace with
`python tools/verify-r105-battle.py <case> --r103-twin-hits`.

**New Game reaches the twin bosses after eight arena knockouts.** The
CPU replay on `928ade38` defeated both optional R103 reinforcements.
The room confirmed their defeats at ticks 47,771 and 48,593. The
bosses activated at 48,652, before the last reinforcement left the
roster at 48,694. At 48,740 both bosses had 618 HP. Gene had 1 HP
and 2,700 G. The run consumed all 15,258 inputs without loading a
save or retrying. The boss fight remains unfinished on this route.
Use `python tools/verify-r105-battle.py <case> --r103-eight` to check
the full CPU recording, including both pickups and the room events.

**Windows reaches the same boss activation.** The hidden, muted Direct3D 11
replay on `928ade38` reached tick 48,740. It presented 48,585 scene frames
and 90 movie frames without a reported renderer, GPU, postprocessing or
window error. CPU and device traces agreed on 22,144 opening player updates,
15,258 later input rows and 66 sound exit polls. The 103 captured scenes
cover the final pickup. The camera still faces a wall at the end, so the
recording does not establish how both bosses look together in combat.

**Six arena knockouts from New Game.** A full CPU replay on `436c7499`
took the R102 exit, used Roulette 14 twice and defeated the third pair
in R103. The last opponent reached zero HP at tick 46,371. The room
credited the sixth knockout at 46,468 and left that actor on the roster
until 46,627. The optional reinforcements had already arrived at 46,527
and 46,556. Gene still had 1 HP when both approached at tick 46,709.
The run consumed all 13,114 input rows without loading a save or retrying.
This earlier recording ends before the extra pair takes damage.

Check the recorded CPU route with
`python tools/verify-r105-battle.py <case> --r103-balcony`.
Enable the gate, Roulette and R103 wave traces when recording.
`--r103-six` checks the earlier endpoint before the sixth removal.

**New Game to R102 on Windows.** A hidden, muted Direct3D 11 run on
`8eeafdb0` cleared R105, selected Continue in R002 and entered R102 with
1 HP and 2,200 G. It presented 37,446 scene frames and 90 movie frames.
The CPU and Windows logs agreed on 22,144 R100 player updates, 6,012
later controller samples, nine menu changes and 53 sound exit polls.
A separate run on `e3b51f40` captured 111 consecutive scene frames
around the last R105 hit. These checks cover recorded input.

**R102 street gate from New Game (CPU).** On `38c9680e`, Gene defeated
11, 16, 2, 8, 3 and 23 in order. The street gate triggered at tick
42,037. Both panels completed their movement at 42,088 and all five
new actors were registered. The replay ended at 42,127 with 1 HP.
All 9,959 planned inputs were consumed. To verify a full CPU recording
made with `GODHAND_QA_R102_GATE_TRACE=1`, run
`python tools/verify-r105-battle.py <case> --r102-gate`.

**Four R102 defeats on Windows.** The muted Direct3D 11 replay on
`d01b4b70` ran for 40,837 ticks and presented 40,683 scene frames and
90 movie frames. The paired check covered 8,849 controller samples,
53 sound exit polls and 22,144 shared updates.

**First R102 defeat on `edb15d56` (CPU replay).** Four kicks took one
enemy from 74 HP to zero. The room counted the defeat at tick 38,617,
then the actor left the roster at 38,650. The run ended at tick 38,992
with Gene alive and the gate closed. Use
`python tools/verify-r105-battle.py <replay-folder> --first-r102-defeat`
to check this route against a private trace. The Windows capture above
ends earlier. Full game progression remains unverified.

**R105 battle and exit on `e3b51f40` (CPU replay).** A New Game run
from an empty card defeated eight regular enemies and the transformed
enemy. Gene survived with 1 HP. The currency total rose from 200 to 2,200.
The original exit interaction reached active R002 at tick 33,427 with
the same HP and currency. All 5,767 R105 controller moves were consumed.
The combat and player-death controls matched the short runs across 50,791
enemy states. The exit was checked in a separate full replay. Run
`python tools/verify-r105-battle.py <replay-folder>` on a matching private
CPU trace to check combat, rewards and the transition.

**Second wave on `00b335ec` (CPU replay).** In a run from an empty
card, four ordinary enemies reached zero HP and the transformed enemy
had 306 HP left. Gene had 6 HP when a follow-up hit on a falling enemy
stopped the run. A second route ended in player death. Both matched the
short replays across 42,645 enemy states. Neither cleared R105.

**CPU verification on `84fc0685`.** Two New Game runs from empty cards
matched the shorter R105 combat replays across 37,339 enemy states.
They stopped at different unimplemented actions. The Windows capture below
comes from an earlier build.

**Windows reached the second R105 wave on `47dbe204`.** A hidden, muted
Direct3D 11 run started New Game with an empty card, cleared the 12-enemy
gate in R100, crossed R003 and fought the opening group in R105. Twenty
consecutive presented frames (30,412–30,431) show two reinforcements
leaving the lift. The same route on CPU also recorded the transformation
of a defeated enemy into a 330 HP demon.

The CPU and Windows logs agree on 22,144 R100 player updates and all
3,192 R105 input samples consumed before Gene died at tick 30,708.
The remaining 720 planned inputs went unused. The run ended at the
31,590 tick limit without a graphics error. This verifies the route up to
death on that earlier build.

**Later CPU checks on `eb1f2e98`.** The demon's projectile can hit two
other types of enemy. Separate replays recorded HP dropping from 124 to
104 and from 50 to 30. Two further checks exercised a reinforcement
attacking directly from idle. These checks use recorded input.

**R105 combat on `49a2f5c4`.** Two CPU replays started New Game with an
empty memory card, cleared the 12-enemy gate in R100 and crossed R003.
Both cleared the opening group in R105 and reached the next reinforcements.

- On one route a defeated enemy transformed into a 330 HP demon. Gene
  knocked it down and it began a recovery flip with 306 HP. At tick
  30,642 seven particles still referred to the old actor during removal
  (`00305B90`). Gene had 9 HP.
- On the other route two kicks reduced a reinforcement from 74 to 50 HP.
  At tick 30,975 another enemy entered a counter branch (`0023E6B0`).
  Gene had 2 HP.

The replays use recorded controller input and stop at those checks. The
rest of R105 and graphics for these fights remain unverified.

**New Game to R105 after the random number fixes.** On `b98f0c21`, a
hidden, muted Windows run with an empty card and recorded controller input
cleared the 12-enemy gate in R100, passed through R003 and entered R105 at
tick 27,474. At tick 27,694 the player still had 18 HP. Direct3D presented
27,542 scene frames and 90 movie frames. The CPU and device runs agreed on
all 22,144 recorded R100 player updates and 27 audio waits. All four graphics
error counters stayed at zero. Four consecutive R105 captures show the
player, an enemy and the HUD. Enemy health bar placement needs review.

That graphics run ended before the first hit in R105. Two empty-card CPU
replays from New Game on `920e9b44` reached tick 31,590 with 6 HP. The
first three R105 enemies reached zero HP at ticks 28,099, 29,032 and
29,301. All three then left the active roster. On one route the cash
balance rose from 200 to 700 and then to 900. Each replay matched its
short diagnostic run throughout R105, including enemy states and resources.

On `44f6eea2` a separate CPU route continued kicking the last grounded
enemy and reached tick 29,590. Another route walked up to the next group
and stopped at `0020A4E8` when the player's kick landed at tick 29,987.

**Earlier Direct3D run from New Game on `73afb2ee`.** A hidden, muted Windows run
with recorded input entered R105 through R003 and reached tick 28,010
with 7 HP. Direct3D presented 27,858 scene frames and 90 movie frames.
All 22,555 R100 player updates matched the CPU run at the same tick and
scene. The 27 game-visible audio waits matched. All four graphics error
counters stayed at zero. Four R105 captures show the player, an enemy
and the HUD. Ground shading and health bar alignment still need review.
R105 remains uncleared. This run ended before the first death.

**Replay change on `92b6f6ae`.** The original game uses unsigned division
to choose an enemy recovery motion. Correcting that choice changes R100
positions from tick 3,330 on the recorded New Game route. Earlier R105
results below apply to the listed builds.

**New Game to R105 on `7f7ab543`.** Two recorded CPU routes passed the
12-defeat gate, confirmed the exit during the paused player update and
ran 2,785 scene frames in R003. In a separate run with Retry disabled,
Gene entered R105 at tick 27,885 and still had 7 HP at tick 28,010.
All 22,555 recorded R100 player updates matched the second CPU replay.
With longer input, the first route reached zero HP at tick 28,015.
R105 remains uncleared. A full Direct3D replay on `003585bf` reached
tick 22,535 before a player aura draw failed.

**R100 gate on `233c854b`.** Two CPU replays from New Game reached 12
credited defeats with 7 HP and no Retry. A 2,000-coin drop raised the
balance from 900 to 2,900. Recorded controller input led through the
gate after the next seven enemies appeared. Near the exit, three more
enemies entered and a strike effect stopped the replay at `0014FB48`.
On the same build, the Direct3D run stopped at tick 12,880 while drawing
a screen distortion.

**Corrected New Game replay on `a612eb18`.** With recorded controller
input, R100 credited the eleventh of twelve required defeats at tick
20,161. Gene had 25 HP at tick 23,000 without dying or using Retry.
A second route reached the last target and reduced its HP from 316 to
259 before stopping at a counter decision. On `7eb69a6f`, a separate
route broke the OM323 object and picked up its drop, raising HP from
10 to 40 at tick 18,470. These CPU replays verify game state only.
Rendering and the room exit still need a fresh run.

**Windows rendering from New Game into R105.** On `4e4db223`, a hidden
Direct3D 11 window presented 24,440 scene frames and 90 movie frames in
24,592 ticks. The run went through R100 and the R003 cutscene into R105
with 2 HP. All 19,159 shared R100 player updates matched the CPU replay
without a tick or scene offset. All 27 sound waits matched. The four
graphics error counters stayed at zero. Three consecutive R105 captures
show the player and HUD. Translucent shapes on the ground and health bar
placement need visual checks. R100 averaged 74.65 ms per loop during
concurrent tests. Real-time performance and rendering after Retry remain open.

**R105 combat after Retry.** On `315c8cc0`, three defeated enemies left
the room in a CPU replay. A 500-coin pickup raised Gene's balance from
400 to 900. He had 40 HP after the third enemy disappeared. Two controller
routes then reached the next group and stopped on the sound of a hit
against Gene. Room completion and Windows rendering after Retry remain open.

**R105 knockdowns after Retry.** On `6492cd5c`, a CPU replay followed
an enemy through stun, a knockdown and hits during the get-up. Gene had
1 HP at tick 27,089 and that enemy had 3 HP. Extending the same controller
input by 1,080 samples preserved all 2,230 earlier Retry inputs and the
recorded player and enemy states. Gene died at tick 27,112. R105 remains
uncleared. Rendering after Retry still needs verification.

**R105 reaction checks.** In a CPU replay on `30261be5`, a sidestep
and a sequence of punches reached a double-damage hit at tick 25,695.
The opponent went from 287 to 281 HP. Gene died at 26,419. Two other
input sequences diverged from earlier runs after the final movement of
an enemy's recoil. R105 remains uncleared.

**Carrying, throwing and collecting gold.** On `98b690b3`, two CPU
replays picked up the same prop at tick 26,851 after Retry. Throwing
it reduced one enemy from 74 to 44 HP. In the other run a hit knocked it
loose. The prop broke and Gene collected 200 gold, raising his balance
from 400 to 600. Both runs reached tick 27,089 with Gene still in R105,
at 73 and 45 HP respectively. The room remains uncleared.

**Movement after Retry.** On `ebcfda1a`, a CPU replay completed 2,230
controller samples after the reload. Gene had 87 HP at tick 27,089 in R105.
A separate Triangle trial interrupted two attacks, reducing the same enemy
from 318 to 306 and then 282 HP. The second hit reached effect creation
at tick 25,327 and stopped there. The room remains uncleared.

**R105 combat after Retry.** On `4e4db223`, two CPU replays each applied
1,470 controller samples after the reload. Repeated punches left Gene at
0 HP on tick 25,980. With a right sidestep in the same opening exchange,
Gene still had 16 HP on tick 26,329. Three enemies had lost health.
The two runs exercise hit reactions, counters and recovery. Neither run
cleared the room. Windows rendering evidence is listed separately above.

**New Game through R003 to R105 and Retry.** On `ea6e4611`, an empty-card
CPU run crossed the R100 gates, took the exit and processed all 28 cuts of
EV02 in R003. R105 became active at tick 24,531 with 2 HP. Gene died at
24,602. A second run matched the first 24,766 native states, confirmed Retry
once and released the button. At 24,859 the continue count was 1 and Gene
was back in R105 with 100 HP. No forced room change or prepared save was
used. This checks simulation and submitted packet data. It does not establish
a rendered playthrough or a win in R105. The R101 save route below is separate.

**R100 gates opened in New Game.** On `75d1b533`, the room credited
defeat 12 of 12 at tick 20,055. At 20,772 both gates had reached their
open angles and the blocking triangle was disabled. The room now counted
19 enemies in total, with seven alive. Gene had 2 HP. The CPU replay
matched 20,642 states from an earlier recording and completed tick 20,791
in R100. The later run above followed the exit to R003.

**R101 save, cold load and Retry.** A separate run on `6f3503c9` started
from a prepared R103 save, returned through R102 and wrote slot 2 on a
private copy of the card. Loading that slot restored control in R101 with
28 HP at tick 740. Two independent starts matched for 850 inputs and
states. On `75d1b533`, the original Retry restored 100 HP after defeat.
The short and continuous routes matched their own earlier recordings for
1,425 and 10,315 steps respectively. The Windows build and 445 selected
native tests passed on this snapshot. Twenty optional checks were outside
the run. These CPU results cover game logic and render commands. The keycard
fight and a continuous New Game playthrough remain unfinished.

**R103 clear and return to R101.** A CPU replay on `83e685d8` loaded
a copy of a prepared R103 save. Gene defeated all three waves and both
bosses. They reached zero HP at ticks 7,232 and 8,140. The room confirmed
the defeats at 7,318 and 8,236. Gene returned through R102, chose Continue
at the save map and regained control in R101 at 9,512 with 28 HP and no
keycards. A second run matched all 9,828 controller samples and states
plus 39 sound exit waits. All six profile files stayed unchanged. All 445 selected native tests
passed on this build. Twenty optional checks were outside the run.

**Direct3D verification.** On `413e2533`, the R103 fight and its aftermath
matched the CPU replay for 8,790 controller samples, 8,790 states and 13
sound exit waits. The device presented 8,407 scene frames and captured
26 world and composite pairs with no reported renderer errors. This
graphics check ends in R103. The two return doors were checked on CPU.

**First hit in the standalone program.** The [hidden keyboard check](tools/hidden-r103.md)
on `bb41ed94` loaded the save through Load and Continue. Square at tick
1,648 hit enemy 2 at 1,659, reducing HP from 74 to 71. The test captured
the next backbuffer and exited normally at 1,673 after 1,366 scene
presentations. It used software mute and targeted window messages.
Audible playback and physical controllers remain separate checks.

**R103 arena, twin boss fight and Retry.** On `9c92a18b`, a prepared R103
save led through all three waves. The room registered the sixth defeat at
tick 3,929. Both bosses entered at 3,988 with 621 HP each. At 5,715 the CPU
trace showed 414 and 347 HP. Gene fell at 5,846. Choosing Continue restored
him to 100 HP and reset the encounter. The next attempt reached wave two
at 7,121. Gene had 50 HP at the 7,139-tick limit.

CPU and native Direct3D matched all 7,139 controller samples and gameplay
states, including the restart, and all 26 audio waits. Direct3D presented
6,755 scene frames with no draw skips or reported renderer errors. The run
captured 24 paired world and composite frames. All 445 selected native tests
passed on this build. A later CPU run on `5786108c` continued through tick
7,363. These earlier runs cover the defeat and retry branch.

**From the R102 gate to the R103 arena.** Starting with a prepared R102 save,
Gene fought through the double gate with 1 HP and took the next exit.
On `6b6a8043`, Circle at tick 17,391 opened the route to the save map.
Choosing Continue led into R103 at 17,775. The native Direct3D replay
matched all 18,821 input and state pairs, including the cutscene and
return to control. It presented 2,797 scene frames with two earlier draw
intervals skipped and reported no renderer errors.

On `7338623b`, the same route continued through defeat and Retry.
Gene was back in combat with 100 HP. The CPU and Direct3D replays
matched all 19,388 pairs and 58 audio waits. Direct3D presented 3,363
scene frames with the same draw skips and no renderer errors. All 445
selected native tests passed. On a subsequent CPU build, `8c6db9dc`,
the first enemy defeat in the arena triggered wave two. All 21,254 pairs matched.
The three-wave run above starts from a later save.

**R102 from a prepared save.** Gene crossed the double gate with 1 HP on
the native CPU build `7993b4fa`. The sixth defeat registered at tick
16,032. Entering area 15 triggered the gate and five new actors at
16,721. The two panels moved apart over 50 updates. Gene crossed the
former collision plane at 16,975. A Direct3D replay matched all 17,004
inputs and states, presenting 3,551 scene frames with two earlier drawing
intervals skipped. It reported zero renderer errors.

The later Circle input at tick 17,423 once stopped at 17,454 on an audio call.
After the CORE voice fix in `c7406960`, the full 18,853-pair CPU replay also
entered R103.

On `0152ab9f`, a hidden, muted Direct3D replay matched 16,522 inputs and
states, presenting 3,069 scene frames including defeats four through six.
A second replay on the same build covered the gate camera and the return
to player control. It matched all 16,781 pairs and presented 758 scene
frames. Each replay skipped two early drawing intervals. Both reported
zero renderer errors. All 444 selected native tests passed on this build.
Twenty optional checks were outside the run.

**Earlier R100 New Game.** On `83e685d8`, the room credited the eleventh of
twelve defeats at tick 18,454. The CPU replay matched 19,613 recorded
states. Gene had 2 HP and the last counted enemy had 50 HP. The gate
was still closed. This route has yet to reach the prepared-save runs.

**Earlier R100 run.** A CPU run on `bb41ed94` with no existing save matched
18,500 recorded states and all 16,314 controller updates through the last
poll at tick 18,458. The transformed enemy reached zero HP at 17,897.
The room credited defeat 10 of 12 at 17,973. The two remaining targets
had 71 and 74 HP. Gene died and the gates stayed shut. A continuous route
from New Game to R103 remains unverified. All 445 selected native tests
passed on this build. Twenty optional checks were outside the run.

**Earlier R100 Direct3D run.** On `9c233e4f`, the room counter reached eight at tick
9,448. This count includes scripted events. The 11,000-tick Direct3D run
presented 10,850 scene frames and 90 movie frames. All 9,135 player
updates matched the CPU run with identical timing. The last gate sample
still showed four enemies and both gates closed. Gene had 2 HP.

**Four R100 New Game routes defeat the first enemy.** On `ef6ea67b` the
enemy reached zero HP and left the active list in each CPU replay.

| Opening inputs | Enemy HP reached zero at tick | Gene's HP at tick 5,200 |
| --- | ---: | ---: |
| Repeated Square | 4,151 | 44 |
| Sidestep followed by Triangle | 3,838 | 60 |
| Sidestep followed by Square | 4,108 | 37 |
| Counter and environmental damage | 4,183 | 54 |

The fourth route collected 1,000 G at tick 4,663 and another 200 G at
4,714. The CPU run reached 7,600 ticks. A separate hidden, muted Direct3D
replay reached tick 5,200, presented 5,050 scene frames and matched all
3,394 recorded player updates. Eight consecutive captures show the crate
breaking and the enemy falling. The main Windows program and both probes
were rebuilt from that revision. All 442 native tests passed across 1,307
build and test steps. These checks cover the opening encounter.

**R102 on a prepared save.** A kick breaks a wooden door and exposes enemies
inside. On `f170ba57`, Direct3D replay matched the CPU run for all 12,210
input and state pairs. It presented 1,743 scene frames, skipping two earlier
drawing intervals. Two other routes each recorded two defeats by tick 12,991.
Those earlier routes ended before the double gate opened.

The ordinary Windows run below was measured separately on `12edf864`.
It launched without arguments on an empty test profile, reached
R100 and accepted movement and Square through its own window. It presented 1,700
scene frames and closed normally at tick 1,868. A separate checker verified the
capture and input logs after the driver rejected an unfamiliar completion label.
Physical controller input and a full room clear remain unverified.

Earlier CPU checkpoints recorded in `0e4b5943` follow.

| Route | Measured result on the CPU QA program | Remaining boundary |
| --- | --- | --- |
| R100 New Game | 15,001 player updates match through tick 17,500 | Gene was defeated |
| R101 counter and getup | 18,929 input and state pairs match | Gene has 11 HP and one key at the cap |
| R101 Retry | 20,500 pairs match through confirmation and reentry | Retry resets the room |
| R102 from a prepared save | The E2 benefit and transformed enemy routes match 10,000 and 9,650 pairs respectively | One defeat recorded, door closed |
| R102 close combat | After the last Triangle input at tick 11,641, the count reaches two at 11,738. Enemy 2 leaves at 11,780. Gene has 36 HP at 12,991 | The door needs at least six defeats and additional room and player conditions |

The transformed enemy now uses its own assets for retreat, recovery, attack
and effects. The comparisons use recorded native runs. PS2 hardware parity
and continuous progression between rooms remain open.

The Direct3D replay matched all 12,991 input and state pairs. It presented
4,413 scene frames and 186 card-interface frames, with 18 pairs of world and
composite captures. Two early draw intervals were skipped. The final combat
sequence was drawn continuously. Trails now preserve vertex depth until pixel
interpolation. Their appearance and the lower-left HUD still need comparison
with the original game.

</details>

Game tests set the Windows session for the test process to **10%** and read
it back. Automated Windows tests start software-muted.
Manual launches keep normal sound. Actual listening and physical
controller checks are separate from automated playback.

### Build and run

Supply the version-bound game ISO. The repository contains authored code and
tools; original game data and installed dependencies stay private.

```powershell
.\tools\bootstrap-toolchain.ps1
python -B .\tools\prepare-inputs.py --iso 'X:\your\God Hand.iso'
python -B .\tools\build-project.py --only main
```

Double-click `.work/builds/main/build/windows-native/godhand-windows.exe` with
one ISO in the project root and FFmpeg under `.tools/ffmpeg-*/bin/ffmpeg.exe`.
Explicit ISO, profile and FFmpeg paths are also supported. WASD moves; Z/C/X/Esc
map to Cross/Square/Circle/Triangle, and Enter to Start. Exit4 reports an
unfinished native operation. This remains a development build.

[Detailed build, launch and QA commands](docs/BUILDING.md) ·
[Measured progress](docs/PROGRESS.md) · [Machine-readable state](docs/progress.json) ·
[Evidence tools](docs/EVIDENCE_TOOLS.md) · [Attribution](NOTICE.md)

Builds use two shared roots, `.work/builds/main` and `.work/builds/test-tools`,
plus a shared cache. The full suite still executes every selected test when
verified executable reuse is enabled.
`tools/summarize-cpu-frontier.py CASE --output FRESH.json` summarizes recorded
frontier/source/voice observations without running or repairing the game.
`tools/summarize-device-actors.py` summarizes recorded successful submissions;
the draw-skip planner can explicitly retain required drawing intervals.

The independent [PS2 source-port skill](skill/ps2-source-port/SKILL.md) is maintained
for reuse. [Earlier README and measured routes](https://github.com/idantony/godhand-windows/blob/c320866350a1be981fc5bb9519000331f029be3e/README.md)
retain their own versions. Local commits preserve rollback; public pushes mark
substantial verified milestones.

## 简体中文

这是尚未完成的《神之手》PS2→Windows 原生源码移植。项目采用 OpenGOAL 式方法，恢复可读的
原游戏行为，并替换平台服务。独立程序加载用户自己的游戏数据，不打包 PS2 模拟器，也不重做玩法。

**Windows 版能渲染开场战斗并响应手柄输入。**
Windows 图形版也已显示 R605、R704 的登场过场。

[构建与运行](#构建与运行) · [验证记录](docs/PROGRESS.md)

**敌人现在共用原版的攻击选择和恢复规则。**
两张待机动作表各有 125 项，分别指向 38 个不同入口。共用的选择器保留了
原版抽取随机数的时机，包括何时多抽一次，以及何时根据手持武器替换动作。
另两张表负责眩晕和恢复。玩家查找物件和显示拾取提示也共用同一套资格判断。

玩家受击后，程序会先检查攻击者当前手里的武器，再决定是否追加刀刃音效。
测试覆盖了连击的两次命中，保留了敌人原来的房间和出生编号。部分子动作仍会
停在尚未移植的原版调用处，整场战斗还在验证。

**敌人按原版分派表选择正面受击动作。**
原表的 127 个入口指向 15 段逻辑。有的随机选动作，有的使用固定动作。
如果武器还在手上，原版会在抽取后覆盖结果。恢复后准备还击时，
程序会再次核对实际播放的动作。两种武器共用挂接、掉落和捡回流程，
各自保留原来的落地音效。格挡起手和收招分别读表，反击时已掉落的武器
不再算作手持装备。需要驱动尚未移植的关联对象时，程序仍会停下。
这里覆盖的是动作选择逻辑，完整遭遇战仍在验证。

**物件击倒敌人后，同一次命中的信息会保留到落地。**
即使物件已经消失，受击反应、声音和特效仍能使用当时记录的碰撞信息。
两段动作、速度和落地行为由原版四张表选择。117 个索引对应 13 种分支组合。
这里验证了选择规则，各类敌人的完整实战表现仍需检查。

**场景物件的伤害和敌人递出的奖励现在都能追溯到原对象。**
物件破碎时的撞击可以击败变身敌人。伤害取自真实碰撞，是否翻倍取决于
当时的动作标记和冷却状态。重型敌人会递出初始化时已经选好的物品，
物品一直跟随原持有者，直到被领取或解除绑定。另有独立测试触发了
屋顶两处破坏事件及后续增援。

普通输入回放运行了 6,070 帧，玩家、敌人和事件的 44,222 条记录与基线一致。
独立 Windows 程序还在隐藏窗口、静音条件下运行了 850 帧。这些检查覆盖开场，
完整游戏流程仍待验证。

**敌人按原版分派表共用接近、拾取和击倒逻辑。**
走位表的 125 个入口指向 25 段逻辑。当前原生分派覆盖其中 23 段、121 个入口。
其余 4 个入口需要先播放音效或驱动关联对象。捡回地上的武器会保留同一件物品。
武器掉落后，追加踢击可以打断落地动作，不会再次抽取掉落随机数。

**受击反应现在按正在播放的动作和原版分派表判定。**
玩家攻击、变身攻击和场景物件碰撞共用起身反击规则。反击判定失败时，
敌人可以接着播放原来的起身动作。防御计时结束后，格挡会恢复刚扣的血量，
不再抽取反击随机数。受击与移动共用动作和序列表，测试会在动作切换中途暂停，
恢复后检查血量和下一次随机数。

**撞墙和落地动作现在共用原版四张动画表。**
游戏按敌人当前类型、撞墙方向和恢复阶段选择动作与序列，修复了误用另一种敌人动画的问题。
静音 Windows 测试与 CPU 回放的 3,440 次状态采样全部一致，撞墙前后选定的 110 帧全部呈现。
这次测试跳过了其他区间的 2,427 帧绘制。下一击会同时核对上次攻击和撞墙造成的两笔伤害。

**连续命中时可以识别敌人正在播放的背后受击和抓取动作。**
抓取中的敌人挨打后可以继续抓取。致命一击则按原版倒地表处理。普通攻击与抓取共用
双倍伤害的计时判定。

**敌人朝两个方向冲撞时共用动作、攻击范围和特效逻辑。** 眩晕中的敌人受到普通伤害
也可能被击飞。双倍伤害的冷却结束后，符合条件的命中也会触发击飞。敌人倒地后再次
挨打时，继续按原版倒地分支处理。另一轮 Windows 测试的 6,050 条状态记录均与 CPU 回放一致，
实际呈现了 916 帧场景，其中包含冲撞和后续命中附近选定的全部 180 帧。测试跳过了其他
区间的 4,967 次绘制。另一组开场输入已通过镜像防御。动作、受击和三个音效库共用待机动作表，
音效请求会核对原版动作序列中记录的触发时间。九条受击路径现在共用一套血量和伤害
累计逻辑。即使敌人撞墙后血量已经归零，破碎物件的后续命中也能继续处理。

五组开场输入分别完成了 6,050 帧 CPU 测试。包含死亡重试的那组输入又在静音
Windows 测试中跑了一遍，6,050 条状态记录和 14 次切场音频等待结果都与 CPU
版本一致。实际呈现了 1,061 帧场景，包含防御和物件碰撞附近选取的全部 230 帧，
另跳过了 4,821 次绘制。这次对比只覆盖开场战斗的一部分，比较的是两个原生版本。

**敌人初始化现在读取原版行为表和攻击威力表。**
模型置换后，游戏按当前敌人类型选择六项行为，受击时沿用这套规则。
原版使用固定威力倍率的敌人不再随难度额外增伤。一次静音 Windows 回放与 CPU 版
的 2,856 个状态一致，连续命中和反击所在的 160 帧全部呈现。

**徒手敌人现在共用扣血和落地规则。**
前后两击的威力可以不同。每次命中按当前血量扣一次伤害，击飞落地时按剩余血量决定死亡或起身。
隐藏静音的 Windows 回放与 CPU 回放的 3,100 次状态采样一致。两段选定的战斗共 205 帧，均已实际呈现，其他区间共跳过了 1,992 帧绘制。其他输入仍可能停在尚未支持的攻击或物件命中。这次核对了运行状态和画面呈现记录，未比较像素或音频。

**站立受击现在共用动作选择和墙面检测。**
8 处受击流程已改为查询原版数据表，决定受击动作和是否检测墙面。战斗测试覆盖普通命中、暴击、倒地和动作切换中断后的重试。其他攻击和反击分支仍待恢复。

**开场战斗已能连续处理击飞、敌人互撞和场景破坏造成的伤害。**
一次原生 CPU 回放中，暴击扣了 20 点血。敌人被击飞后撞到同伴，接着撞墙，又被破碎的木板击中。
敌人血量归零后再受追击，会再次被击飞、撞墙，随后进入死亡动作。另一次回放中，10 点撞击伤害扣完了剩余的 4 点血。两次 CPU 回放都跑到了第 2,280 帧。带渲染的 Windows 测试版在隐藏、静音模式下重放了追击那一组输入。全部 2,280 帧记录的输入、玩家状态、位置、房间和随机数采样都与 CPU 版一致。这次测试绘制了命中过程，跳过了其他三个区间的绘制。此前全程绘制的回放在测试超时前比对了 2,235 帧，记录一致。未比对画面像素和音频。
空中受击和血量耗尽后的反应共用一组原生动作处理函数，由用户游戏数据中的两张原版表选择。

**暂停菜单现在可以打开地图并返回。** 暂停、过关结算和门口存档共用一个菜单管理器。
普通地图显示当前章节和位置，返回时保留选中行，按 Start 可继续战斗。
Windows 版与原生 CPU 测试版在 2,100 个更新周期中的 12 项状态一致，Windows 实际呈现了
991 帧。另一次回放打开了首张已解锁照片。24 条照片记录共用一套翻页流程。
**暂停菜单已可打开轮盘装备页。** 备用招式由原版 28 行表生成，物品拾取、装备页和战斗
共用同一份已获得标记和 10 个装备槽。Windows 回放从新游戏打开空的备用列表，返回并继续
战斗，2,100 次更新中的 12 项状态与 CPU 版一致，实际呈现 991 帧。另一项原生测试用有
备用招式的存档把 1 号换成 12 号，再将同一份存档交给战斗轮盘。1 号仍归玩家所有，
轮盘中已换为 12 号。此次验证到轮盘生成，其他子菜单和部分战斗动作仍待完成。

**战斗轮盘现已读取原版两张分派表。** 31 个指令编号对应 19 个动作。原生测试使用 R100
和 R103 中已登记的敌人，检查近距离、远距离和无目标时的选择结果。4 个近战动作共用玩家
更新流程和攻击参数。其中 5 号和 17 号使用原版玩家模型和攻击判定，动画和镜头服务由测试
回调提供。首次命中扣两格，中途重试不会重复扣费。各招式的完整受击反应和 Windows 实战
仍需验证。

**5 种敌人已共用原版徒手出招逻辑。** 距离和热度决定可选的招式，只有类型 216
会在远距离额外抽取一次。用 R500 数据创建的敌人已验证这一招的两种拖尾记录。
[动作对比工具](docs/EVIDENCE_TOOLS.md)能检查多个资源包的事件顺序。
各资源包在实际战斗中的表现仍需分别验证。

**8 种 MD2 攻击已共用一张动作表。** 出招、受击中断和特效创建都按实际发出的动作和序列处理。
原生测试在 R100、R105 分别验证了全部 6 种拖尾的绘制和自然回收。MD0 的动作、命中和声音也已
共用一套攻击查询。徒手 MD4 敌人倒地后再次受击，能继续播放受击动作，血量保持为零，
击杀只结算一次。这条逻辑已可在 R101 以外使用。

**敌人移动和徒手出招会跟随当前敌人类型。**
五类敌人共用出招逻辑。步行动作按换模后的类型选择，每个角色仍使用自己的动画和声音数据。
R500、R501 和 R701 三段辅助检查点回放共 66,198 条状态记录，与上一轮测试版本一致。

**转身动作改为读取原版的两张方向表。** 127 个索引对应 19 组处理逻辑。
敌人决策、动画播放和动作接续共用查询结果。测试逐项核对正反方向的资源，
并在内存中交换表项，确认动作随之改变。角色登记和装备仍各自校验。

开场战斗使用脚本输入手柄操作，Windows 后台静音回放的 6,070 次更新中，
12 项状态均与 CPU 回放一致。Windows 实际呈现 1,206 帧，跳过 4,697 次绘制。
CPU 记录显示第 5,837 次更新结算了第 6 次击杀，第 5,978 次更新玩家血量归零。
这些测试只覆盖了部分开场战斗，完整通关和全部拖尾在实战中的表现仍需验证。

**敌人死亡和场景物件共用一套掉落抽取逻辑。** 各入口保留原版最后一步的选择规则。
续关达到四次后，物品创建中断再试会保留已选物品和随机数状态。站立死亡动作由
原版 117 项表中的 10 个分支选择。

**普通攻击和受击恢复现在共用背后反应逻辑。** 原版两张表分别有 113 项和 118 项，
对应 5 个和 3 个不同的目标。两条攻击路径共用首次判断，后续恢复函数保留了各入口的
朝向条件和随机取值顺序。可选附属物的 27DD00 检查仍待恢复。

**敌人的后续动作由原版 122 项分派表选择。** 选择过程保留了原版取消判断和随机取值的顺序。
已登记的普通近战动作会保留出招时选定的动画与序列，避免难度变化后在收招时重新选招。
连续攻击已覆盖敌人格挡后返还本次伤害的情况。

**开场战斗又有两招能完整走到敌人起身。** 原生 CPU 版分别用两个出招时机验证了
击飞和撞墙，敌人落地后能重新行动。另两组诊断回放强制触发空中脱身，验证了后续转向和攻击。
这一批 Windows 启动检查只覆盖渲染和静音设置。

**已从第一关满血首领战连续走到赌场牌桌。** 原生 CPU 测试只给玩家补血，
连续出拳和连续踢击两条路线都打完了首领的 1,000 点血量。结算后步行到视频扑克桌，玩完一局后返回大厅。
另一路线验证了两页对话和关闭后的移动。
[最后一击](docs/PROGRESS.md#r104-finishes) · [大厅与牌局](docs/PROGRESS.md#casino) ·
[Windows 实战同时命中](docs/PROGRESS.md#r104-trades)

**Windows 版已实测从标题读档、挑战第一关首领，并在战败后重试。**
测试用键盘操作，双方保留正常血量。重试后又运行了 100 次玩家更新。
[R104 战斗测试与限制](docs/PROGRESS.md#r104-retry)

**Windows 版新建存档并重启读回后，已能打出初始四连拳。**
另一次原生 CPU 测试在战斗中打开技能宝箱，也核对了重复领取的金币奖励。
[测试条件与结果](docs/PROGRESS.md#r104-equipped)

**从空存档开局，已连续跑到片尾并回到开场战斗。**
原生 CPU 测试用脚本操作和战斗辅助走过八关，中途未读检查点。
Windows 全程连续渲染和正常手玩仍待验证。[路线和限制](docs/PROGRESS.md#fresh-start)

**Windows 版现在能运行老虎机、吉娃娃赛跑、二十一点和视频扑克。**
辅助测试领到了老虎机和赛狗奖金，结算后可以继续操作。CPU 测试还验证了
普通厅和 VIP 厅的下注与退款、奖券发放和连续两场赛狗。
[赌场测试与已知限制](docs/PROGRESS.md#casino)

**辅助测试已从第四关连续走到结局。** 原生 CPU 测试从 R400 开始，经过
82,019 次更新，走完片尾并回到 R100。另一次 Windows 测试从最终战进入片尾，
连续 9,518 次更新的游戏状态与对应 CPU 回放一致。声音时序仍有差异。
[路线与测试范围](docs/PROGRESS.md#late-route)

**辅助测试已走完片尾并回到第一关。** 从第五关 R501 开始，原生 CPU 测试连续
经过第六至第八关，途中没有再读检查点。测试使用了指定站位、门卡、标记击败
和降低首领血量。另一次通关生成的存档已由新 Windows 进程成功读回。
正常操作从头到尾通关仍待验证。[路线、画面与存档测试](docs/PROGRESS.md#stage8-finish)

**Windows 版已在辅助测试中进入第八关。** 三段检查点回放覆盖第七关的竞技场、
大门和结算。测试补给卡片并将首领标记为已击败，游戏执行开门和进入 R802 的流程。
[路线和验证范围](docs/PROGRESS.md#stage8-entry)

**Windows 版已在辅助测试中进入第七关。** 三段检查点回放覆盖第六关的援军、
过桥和进入 R700 的流程。测试在首领登场后将其标记为已击败。
[游戏状态、画面和声音时序验证](docs/PROGRESS.md#stage7-entry)

**Windows 版已在辅助测试中进入第六关。** 从第五关首领房出发，游戏依次播放
胜利过场、结算和两段剧情，中间经过地图选择。测试在首领出场后移除了他，
普通操作能否打赢这场战斗仍待验证。
[路线、检查点与声音时序](docs/PROGRESS.md#stage6-entry)

**Windows 版已进入第五关，并在辅助测试中完成炮战。**
分段回放覆盖了地图转场、人质救援的两种结局和登船路线。测试工具控制瞄准和开火，
游戏判定 16 发命中 15 发，奖励 2,500 金币。随后测试工具清掉甲板上的四名敌人，
继续进入 R503。音效队列的时序仍有差异。
[第五关验证结果、辅助操作与限制](docs/PROGRESS.md#stage5-ship)

**Windows 版已从第四关工厂入口跑到关卡结算。**
辅助回放触发工厂逃脱过场，再把 R401 首领降到 1 点血，用拳击完成最后一击。
9,306 次游戏状态采样与 CPU 回放一致，声音队列时序仍有差异。
[工厂路线、画面检查和测试辅助](docs/PROGRESS.md#stage4-factory)

**Windows 已经从第三关结算和地图菜单进入第四关。**
辅助回放把 R302 首领降至 1 点血，用拳击完成最后一击，经过两段过场进入 R400。
10,172 次游戏状态采样与 CPU 回放一致，声音队列清空时间仍有差异。
[路线、画面检查和限制](docs/PROGRESS.md#stage4-entry)

**Windows 已能显示 R301 的炮战和桅杆倒下的过程。**
辅助回放命中全部 15 炮，27,022 次游戏状态采样与 CPU 一致。两边的声音队列清空
时间仍有差异。另一次 CPU 测试验证了炮战失败后选择重试并恢复战斗。
[结果与测试条件](docs/PROGRESS.md#stage3-mast)

**Windows 已能显示第三关街道拿钥匙、开门和 R303 首领战。**
首领击中玩家，玩家生命值从 100 降到 72。另一次 CPU 回放使用辅助定位，
把目标降到 1 点血后出拳击倒首领，拾取下一把钥匙并进入 R304。
常规血量下的完整战斗仍待验证。
[路线、画面与音频限制](docs/PROGRESS.md#stage3-keys)

**Windows 图形版辅助测试已在 R101 拿齐三张卡，开门进入 R104 首领战。**
另一次 CPU 回放从 R102 的战斗出发，经过 R103 重试战、侧门四波敌人和第一关结算，
进入第二关。这条路线把 R104 首领的血量调至 1。
[测试条件与尚未通过的部分](docs/PROGRESS.md#rematch-and-cards)

**R102 的手柄输入测试已在不改血量和位置的情况下击败两名敌人。**
另一次 Windows 辅助测试用 10 次和 20 次命中打完两场末战，写入通关档并返回 R100。
连续 14,368 次更新的已记录游戏状态与 CPU 回放一致。测试脚本移动角色时，
部分抽帧没有拍到交战双方。[战斗测试与限制](docs/PROGRESS.md#extended-fights)

**Windows 版两次在测试辅助下走完结局、写入通关档并返回 R100。**
测试把 R801 末战首领调至 6 血和 9 血，玩家攻击分别打出最后两击和三击。
图形版与 CPU 回放分别连续核对了 4,226 次和 6,826 次游戏更新，记录的状态全部一致。
这两次测试只在选定的时段绘制画面。另一次测试全程绘制了 2,450 次更新，
从标题菜单读入通关档副本，回到首个房间并进入战斗。

从新游戏开始、全程无辅助通关仍待验证。[测试条件与结果](docs/PROGRESS.md#windows-clear-reload)

<details>
<summary>展开查看以往测试结果与适用范围</summary>

**从 R200 出发的无画面辅助回放已击败原始 2,500 血的 R700 首领，并走完结局。**
测试写入通关档后回到 R100。回放使用了脚本输入、定位、玩家保护、遭遇战辅助、
其他敌人降血和片尾快进。普通操作连续通关仍待验证。
[路线与存档验证](docs/PROGRESS.md#campaign-em76)

**辅助测试已击败初始血量为 2,500 的 R700 首领。**
第 42,438 帧的最后一拳扣掉了 20 点血。首领完成死亡动作，无画面版随后进入
R702。Windows 版与无画面版从第 719 到第 42,964 帧的记录状态逐帧一致。
Windows 隐藏窗口只绘制了选定时段。测试使用脚本输入、定位和玩家保护，
普通操作击败首领仍待验证。
[首领战验证与限制](docs/PROGRESS.md#tower-combat)

**两次无画面辅助回放都保留了 R700 两座塔各 200 点原始耐久，并在陷阱死亡后续关。**
两次都从 R200 经过结局回到 R100，73,500 帧游戏状态一致。R700 首领仍使用了
1 点血辅助。另一次 Windows 实测渲染了续关菜单、重新交战和升降装置交互。
普通操作能否连续通关仍待验证。
[陷阱与续关](docs/PROGRESS.md#tower-retry) · [塔楼战](docs/PROGRESS.md#tower-exit) · [路线验证](docs/PROGRESS.md#native-flags) · [首领登场](docs/PROGRESS.md#boss-openings) · [战斗与画面验证](docs/PROGRESS.md#reinforcements) · [炮战](docs/PROGRESS.md#cannon) · [缆车](docs/PROGRESS.md#gondola)

**一次辅助测试已从新游戏跑到结局，写出通关档并返回 R100。**
另一次 Windows 图形测试成功读回了这次生成的通关档。长流程测试关闭画面显示，
使用锁血、降血、定位和跳关辅助，提前将 344 条房间配置记录标成已击败。
普通玩法能否全程通关仍待验证。
[流程、存档和画面验证记录](docs/PROGRESS.md#campaign-clear)

### 历史版本

**从空存档开始的辅助回放已进入第二关。** 玩家在 R102 击倒六名敌人，
随后击败 R103 双首领和 R104 首领。R104 首领自行选招。测试使用了锁血、
降血、跳过部分小怪和补门卡。另一次 Windows 图形回放也进入第二关，截到了 R200 的火场。
[第一关路线、测试手段和限制](docs/PROGRESS.md#new-game-stage-two)

**辅助测试已用玩家出拳结束最后两场战斗，走完结局和片尾，写入通关档后回到 R100。**
三次 Windows CPU 回放都经过 86 段房间和菜单。测试使用锁血、定位、降血和自动按键，
跳过了其他部分战斗，未显示画面。另有一次在 R806 切换招式时命中，回放中断。
旧版普通新游戏曾到达 R103 双首领。近期重放同一套输入时，玩家在 R102 阵亡。
[终战、存档验证和剩余工作](docs/PROGRESS.md#final-fights)

**第五、六章首领现在能被玩家击倒，战斗结束后关卡脚本会继续执行。**
两次独立的 Windows CPU 测试把首领降至 1 点体力，用方块键打出最后一击，
完整播放战后过场并进入结算房间。另有三条长回放用 Start 跳过战后过场，
存档后返回 R100。测试关闭了画面显示，部分战斗和最终战使用了跳过功能。
普通新游戏目前验证到 R103 双首领。
[验证范围和剩余问题](docs/PROGRESS.md#late-boss-exits)

**第一章的辅助测试已击倒双首领和 R104 首领，进入第二章。**
测试从检查点开始，给玩家锁血并调低敌人血量，最后一击和死亡流程由游戏处理。
另三次 Windows 测试跑到片尾、存档并回到 R100，途中跳过了部分战斗，包括最终战。
这些测试没有显示画面。普通新游戏仍只验证到第一章 R103 双首领战。
[战斗与存档记录、待修问题](docs/PROGRESS.md#chapter1-defeats)

**第二章末战已能同时加载两名随从和首领，击败三人后进入结算。**
先打左边或右边的随从都能过。三次 Windows 辅助测试均走到片尾，
存档后返回 R100。测试将目标调至 1 点血，自动走位和出拳，
其他房间仍有跳战和跳关。本轮只测游戏逻辑，未显示画面。
普通新游戏的无辅助路线仍验证到 R103 双首领战。
[战斗、存档与剩余缺口](docs/PROGRESS.md#stage2-trio)

**第二章首领能抓住玩家，玩家也能挣脱后再出拳。**
从同一重试点出发，放任首领摔击会损失 23 点血，测试中把玩家调至 1 点血则会
再次进入重试。玩家也能在首领出招时打断他。这组 Windows 逻辑测试走了捷径，
单独测试首领，未显示游戏画面。两条辅助片尾路线均返回 R100。
普通新游戏无辅助路线仍验证到 R103 双首领战。
[战斗测试与剩余缺口](docs/PROGRESS.md#stage2-hold)

**两条辅助路线都已击倒第二章首领，并在片尾后返回 R100。**
Windows 逻辑测试先后完成 R203 三人战、R206 石块和拉杆机关、R202 开场、
出拳击倒首领和离场事件。测试将这四名敌人调至 1 点血，省去 R202 两名随从，
另有多处跳战，未显示游戏画面。普通新游戏无辅助路线仍验证到 R103 双首领战。
[战斗、路线和测试范围](docs/PROGRESS.md#stage2-contact)

**Windows 辅助测试已能在第三关首个房间 R300 带敌人和物件连续运行。**
经第二关结算和地图切换进入 R300 后，游戏逻辑连续更新了 1,442 帧。直接跳房复测
连续更新了 898 帧。两次均使用开发辅助，未显示游戏画面。无辅助新游戏的最远
实测位置仍是 R103 双人战。
[测试路线、辅助方式和待验证内容](docs/PROGRESS.md#stage3-updates)

**第二关的开发测试已到 R204 炸弹战和 R205 加载阶段。**
一条辅助路线播放了 R204 开场并点燃炸弹。另一条跳过这场战斗和 R201 的机械装置，
测试从 R201 进入 R205。普通程序也已从标题界面读取独立测试存档，进入 R104 开场。
[测试路线、辅助条件与限制](docs/PROGRESS.md#stage2-branches)

**无辅助新游戏已到 R103 双头目战。**
在 `83489db6` 上，两次 Windows CPU 回放均从无记忆卡的新游戏开始，未续关，
到达第 49,928 步时主角剩 31 点生命，两名头目分别剩 376 和 352 点。
静音 Direct3D 11 回放的状态与记录一致。已抽查 15 帧画面，部分倒地镜头有遮挡。
[八名敌人的击倒记录和双头目战](docs/PROGRESS.md#r103-eight-twins)

**从新游戏出发，未续关打倒 R102 的六名目标和 R103 的前六名敌人。**
`1ace940b` 修正了眩晕判定表。两次 Windows CPU 回放都在玩家剩 1 点生命时
迎来两名援兵，验证截止到下一次受击之前。本轮只验证了游戏逻辑。
下方 R101 的记录对应各自的旧版本。
[战斗记录与验证范围](docs/PROGRESS.md#r103-six-no-continue)

**已打完 R101 侧门战斗区第三波，第四波三名敌人均已落地并开始追击。**
在 `036a6119` 上，两次 Windows CPU 回放都从新游戏开始，全程未续关。
玩家剩 1 点生命，持有两张钥匙卡，两次均在同一个敌人响应同伴的动作上停下。
第四波战斗、第三张卡和开门流程仍待验证。此处的实际画面和现场音频尚未核验。
[第三波战斗和第四波追击记录](docs/PROGRESS.md#r101-wave-three)

**已打完 R101 侧门战斗区第二波，第三波八名敌人均已登场。** 在 `2747f475` 上，
两次 Windows CPU 回放均从新游戏开始，全程未续关。玩家还剩 7 点生命，持有两张钥匙卡。
八人落地后，两次回放分别停在敌人抓取和玩家踢中冲刺敌人的处理上。战斗和画面验证尚未结束。
[第二波及后续战斗记录](docs/PROGRESS.md#r101-wave-two)

**已打完 R101 侧门战斗区第一波。** 在 `558891fd` 上，两次 Windows CPU 回放
都从新游戏开始，击败三名敌人，全程未续关。第二波登场时，玩家还剩 7 点生命，
持有两张钥匙卡。两次均在第 65,870 步停在重型敌人的登场语音。
[第一波验证记录](docs/PROGRESS.md#r101-wave-one)

**已带两张钥匙卡进入 R101 侧门战斗区。** 在 `1dcab74f` 上，两次 Windows CPU
回放都从新游戏开始，全程未续关。第一波 3 名敌人登场，吉恩还剩 1 点生命。
两次均停在第 64,453 步，一名敌人正从追赶转入配合攻击。第三张卡和主门仍待验证。
[侧门战斗区验证记录](docs/PROGRESS.md#r101-side-arena)

**已在 R101 拿到两张钥匙卡。** 在 `5bce1db6` 上，两次 Windows CPU 回放以相同输入
从新游戏开始，均未使用记忆卡或续关。第 62,793 步，第二张卡进入背包，吉恩还剩
1 点生命。两次都停在第 62,886 步新生成的恶魔开始后撤时。
[拾卡与变身验证记录](docs/PROGRESS.md#r101-cards)

**此前从双首领战返回 R101。** 在 `04d17a61` 上，两条 Windows CPU 回放都从无记忆卡的
新游戏进入楼上区域。第 62,146 步，楼上第一名被击败的敌人退场。吉恩挣脱了
持卡敌人的抓取，当时还剩 29 点生命和 1 张钥匙卡。第二张卡仍在敌人身上。
两条路线随后分别停在尚未恢复的战斗分支。
[楼上区域验证记录](docs/PROGRESS.md#r101-upper)

**从新游戏打完 R103 双首领战。** 在 `fe0d8c0f` 上，Windows CPU 回放从无记忆卡的
新游戏开始，两次都运行到第 54,450 步。竞技场脚本在第 54,335 步确认两名首领死亡，
第 54,411 步开放返回出口。吉恩剩 3 点生命，持有 1,900 G。
两次延长回放都在第 54,642 步回到 R102，恢复控制后运行至第 54,804 步。
这批 CPU 回放验证了游戏状态和音频时序，画面验证范围见下文。
[战斗和出口验证记录](docs/PROGRESS.md#twin-exit)

**R103 双首领战的实机画面。** Windows 静音 Direct3D 11 回放在 `78740e1f`
上运行到第 51,458 步，拍到了冲击波、两名首领互撞和撞墙。另两次 CPU 回放在
`7da4cb0e` 上运行到第 51,904 步。两名首领分别剩 388 和 295 点生命，玩家剩
1 点，战斗仍在进行。[分项验证结果](docs/PROGRESS.md#twin-kicks)

**R103 双首领战后续。** `78740e1f` 的两次 Windows CPU 回放都到了第 51,458 步。
冲击波命中一名首领，他撞上同伴后又撞墙。玩家继续追击，两名首领分别剩 412 和
331 点生命，玩家剩 1 点，战斗仍在进行。[回放详情](docs/PROGRESS.md#twin-contact)

**较早的 R103 路线。** `2e39535e` 的两次 Windows CPU 回放均在击败八名对手后，
用同一次冲击波把两名首领打到墙上。第 51,254 步结束时，玩家剩 10 点生命，
两名首领分别剩 472 和 371 点，战斗尚未结束。[回放详情](docs/PROGRESS.md#twin-wall)

**从新游戏到击败 R103 擂台的八名对手。** `b98c8081` 的 Windows CPU
和 Direct3D 11 静音回放均打通 R105，在 R002 选择“继续”，击败 R102 的六名对手并开门。进入 R103 后，
首批八人中的六人和两名增援相继退场。主角拾取两次回血道具和 500 金钱，
结束时剩 10 点生命，场上两名对手各剩 621 点。图形回放呈现了 49,954 帧场景
和 90 帧影片。后续战斗和存读档仍待验证。
[回放范围和待解决的问题](docs/PROGRESS.md#opening-replay)

**R101 门卡与敌人变身。** Direct3D 11 连续回放已显示拾取门卡和两名增援
同时受击。更长的 Windows CPU 回放已验证变身、远程攻击和另一名敌人的
倒地起身。街道战斗仍未打完。
[验证范围和待修问题](docs/PROGRESS.md#r101-street-transform)

**R102 开门与 R103 竞技场开局。** `b1c5c810` 的 Direct3D 11 连续回放
已画出街区大门打开、两名增援穿过大门的过程。另一次 `9db48c9b` CPU 回放
以 3 点生命和 5,400 G 进入竞技场，击倒了开场八名敌人中的两名。
[回放记录](docs/PROGRESS.md#standing-gate-arena)列出了靠墙战斗时的绘制缺陷和各项验证的范围。

**R102 连续绘制与持械反制。** `b0e5e1be` 的静音 Direct3D 11 回放已连续绘制到
六名敌人退场后拾取 2,000 G。另一次 `80e3cd32` CPU 回放继续验证了下一名敌人的
两次反制和一次格挡。门仍关闭。[回放记录](docs/PROGRESS.md#r102-street-armed)
列出了两条路线的终点和现存画面缺陷。

**R102 变身敌人退场与拾取。** `b0e5e1be` 的 CPU 回放从新游戏开始，
累计六名敌人退场。主角拾取 2,000 G 后剩 3 点生命，持有 5,100 G。
变身时场上新增一名敌人，因此关卡净计五人，门仍关闭。另一次画面对照
验证了受击特效的拉伸修正。详见[验证范围](docs/PROGRESS.md#r102-street-six)。

**Windows 上的 R102 街区战斗。** `d51e34d0` 的 Direct3D 11 静音回放
从新游戏开始，已呈现到第四名敌人退场。另一次 `0f83b611` 的 CPU 回放
打到第五名敌人退场，主角从 1 点生命回到 21 点。期间有一名敌人变身，
关卡净计击败四人，出口仍然关闭。详见[验证结果与画面问题](docs/PROGRESS.md#r102-street-five)。

**从新游戏进入 R102 街区战斗。** 在 `ed5f6a27` 的 CPU 回放中，主角打通 R105，
在存档地图选继续，带着 1 点血和 2,700 G 进入 R102。两名敌人先后退场，
第二名倒下时生成的变身敌人在空中恢复后发起反击。第 41,460 个更新点，
主角还剩 1 点血。关卡净计击败一人，这条路线的出口仍然关闭。

另一次 Direct3D 11 回放在 `2c707624` 上走到街区入口。该次回放在战斗前结束。
两条路线的证据见[回放记录](docs/PROGRESS.md#r102-transform)。下文较早的结果各自对应当时的版本。

**修正主角受击判定后的 R103，版本 `3b16262a`。** 旧操作会让主角在第 46,829 帧阵亡。
两条新的 CPU 回放路线都从无记忆卡的新游戏开始，全程没有重试，均击败了双首领前的八名敌人。
第一条路线中，主角以 1 点生命进入首领战，把第一名首领打到 582 点生命。第二条路线中，
主角在第 48,781 帧捡到回复道具，生命从 1 回到 31。到第 49,280 帧时，主角又只剩 1 点生命，
两名首领分别剩 594 和 618 点生命。这条路线的 16,023 条输入全部执行，66 次声音等待全部匹配。
这个版本仍需验证双首领战后续和实际画面。下方走得更远的记录对应各自标注的旧版。

**Windows 从新游戏连续返回 R101。** `262f24da` 版 Direct3D 11 静音回放从无记忆卡
状态开始，打完 R103 竞技场，经返回门进入 R102，在地图选择继续。第 54,371 帧，
主角已在 R101，剩 9 点生命和 3,700 G。Windows 共呈现 54,214 帧场景和 90 帧过场。
与 CPU 参考记录共有的 22,144 次更新和 92 次音频等待全部一致，验证工具核对了
109 次画面抓取。部分 R103 战斗画面有重影，界面也有淡淡的重复图像，仍需核实原因和还原度。
可用 `python tools/verify-r100-device-case.py --cpu <cpu> --device <gpu> --output <new-report>`
复核两份配对记录。

**返回 R101 后已击败四名对手。** `b93da9cc` 版 CPU 回放从没有记忆卡的新游戏开始。
四名对手分别在第 54,282、54,460、55,485 和 55,691 帧生命归零，随后退场。
主角在第 56,421 帧开始爆气。到记录上限第 56,483 帧，主角剩 9 点生命和
4,100 G。场上还有两名对手，其中持卡敌人从 322 点生命降到 232 点。
上面的图形回放尚未覆盖这段战斗。
卡片掉落和拾取仍待验证。

**从新游戏连续打完 R103 竞技场，返回门已开启。** 在 `2429dd0f` 版 CPU 回放中，
主角击败全部 10 名敌人，包括两名可选增援。房间脚本在第 52,035 和 52,675 帧确认
两名首领倒下，第 52,751 帧启用返回门。到第 53,037 帧，主角剩 9 点生命和
3,700 G。全程未读档、未重试，用完全部 19,780 条输入。这次记录止于 R103。
可用 `python tools/verify-r105-battle.py <case> --r103-clear` 复核。

**从新游戏连续打到两名首领都受伤。** 在 `85bd9528` 版 CPU 回放中，主角于
第 48,778 帧同时击中两名首领。到第 49,708 帧，首领分别剩 481 和 523 点生命。
主角在第 49,330 帧捡到 200 G，结束时有 2,900 G，剩 1 点生命。回放用完全部
16,451 条输入，两名首领仍在战斗。可用
`python tools/verify-r105-battle.py <case> --r103-twin-hits` 复核完整记录。

**从新游戏连续击倒八名竞技场敌人，进入双首领战。** `928ade38` 的 CPU 回放击败了
R103 的两名额外增援。房间脚本分别在第 47,771 和 48,593 帧确认击倒，
第 48,652 帧开启首领战，最后一名增援在第 48,694 帧退场。到第 48,740 帧，
两名首领各有 618 点生命，主角剩 1 点生命和 2,700 G。全程执行 15,258 条输入，
未读档、未重试。这条路线尚未击败两名首领。
用 `python tools/verify-r105-battle.py <case> --r103-eight` 复核完整 CPU 记录，
其中包括两次拾取和房间事件。

**Windows 版也已触发双首领战。** 在 `928ade38` 版中，隐藏并静音运行的
Direct3D 11 程序到达第 48,740 帧，共呈现 48,585 帧场景和 90 帧过场视频。
渲染器、GPU、后处理和窗口均未报告错误。CPU 和 Windows 两端的 22,144 次开场
玩家更新、后续 15,258 条输入和 66 次声音退出轮询一致。捕获的连续 103 帧
覆盖了最后一次拾取。结束时镜头仍朝向墙壁，两名首领同屏战斗的画面有待验证。

**从新游戏连续击倒六名竞技场敌人。** 在 `436c7499` 版的完整 CPU 回放中，主角从
R102 进入 R103，两次使用轮盘技 14，随后击败第三组敌人。最后一名敌人在
第 46,371 帧生命归零，房间脚本在第 46,468 帧确认第六次击倒。两名额外增援分别在
第 46,527 和 46,556 帧登场，倒地的敌人直到第 46,627 帧才退场。
第 46,709 帧，两名增援正在靠近，主角还剩 1 点生命。全程读完 13,114 条输入，
未读档、未重试。这份较早的记录结束时，两名增援还未受伤。

录制 CPU 路线时需开启大门、轮盘和 R103 波次追踪。用
`python tools/verify-r105-battle.py <case> --r103-balcony` 复核完整记录。
`--r103-six` 可检查截至第六名敌人生命归零、尚未退场的记录。

**Windows 版从新游戏进入 R102。** 在 `8eeafdb0` 版中，隐藏并静音运行的
Direct3D 11 程序打完 R105，在 R002 选择继续，带着 1 点生命值和 2,200 金币进入
R102。程序呈现了 37,446 帧场景和 90 帧过场视频。CPU 与 Windows 两端的
22,144 次 R100 玩家更新、后续 6,012 次手柄采样、9 次菜单变化和 53 次声音
退出轮询均一致。另一次在 `e3b51f40` 版上的测试抓取了 R105 最后一击前后的
连续 111 帧场景画面。上述测试使用预录操作。

**从新游戏打通 R102 街道大门（CPU 回放）。** `38c9680e` 版依次击败
11、16、2、8、3、23 号敌人，第 42,037 帧触发机关，第 42,088 帧双扇门
完全打开，五个新增对象全部登记。回放结束于第 42,127 帧，主角剩 1 点生命值，
预排的 9,959 条输入全部读完。对启用 `GODHAND_QA_R102_GATE_TRACE=1`
录制的完整 CPU 路线，运行 `python tools/verify-r105-battle.py <case> --r102-gate`
即可复核。

**Windows 实机已验证 R102 的四次击败。** `d01b4b70` 版静音 Direct3D 11
回放运行了 40,837 帧，实际呈现 40,683 帧场景和 90 帧视频。与 CPU 路线
配对核验了 8,849 次手柄采样、53 次音频退出轮询和 22,144 次共同更新。

**`edb15d56` 版 R102 首次击败敌人的 CPU 回放。** 四次踢击将一名敌人的生命值
从 74 降至零。关卡在第 38,617 步计入击败数，第 38,650 步敌人从场上移除。
第 38,992 步测试结束时主角仍存活，大门尚未打开。有对应的本地回放时，可用
`python tools/verify-r105-battle.py <回放目录> --first-r102-defeat` 检查这段流程。
上面的 Windows 抓帧止于这场战斗之前。完整游戏流程仍待验证。

**`e3b51f40` 版 R105 战斗与出口的 CPU 回放。** 从空存储卡开始新游戏，玩家击败
8 名普通敌人和 1 名变身敌人，剩余 1 点生命值，金币从 200 增至 2,200。
使用原版出口互动后，第 33,427 帧进入 R002，生命值和金币均保留，
R105 的 5,767 次操作全部用完。胜利和阵亡两条对照路线与短回放逐项比对，
共 50,791 条敌人状态一致。出口另用一条完整回放验证。有对应的本地 CPU
回放时，可运行 `python tools/verify-r105-battle.py <回放目录>` 检查战斗、奖励和换场。

**`00b335ec` 版 R105 第二波 CPU 回放。** 从空存储卡开局后，四名普通敌人的
生命值归零，变身敌人还剩 306 点。玩家剩 6 点血时，回放停在对倒地中敌人的
追加命中。另一条路线中玩家死亡。两次回放与短回放比对的 42,645 个敌人状态
均一致。这两条旧路线均未清场。

**`84fc0685` 版 CPU 回放验证。** 两条路线分别从空存储卡开始新游戏，与 R105
短回放逐项比对，共有 37,339 个敌人状态一致。两条路线分别停在尚未实现的动作上。
下方 Windows 画面验证来自较早的版本。

**`47dbe204` 版 Windows 程序到达 R105 第二波战斗。** 隐藏、静音的 Direct3D 11
程序从空存档开始新游戏，击败 R100 的 12 名敌人，经过 R003，打完 R105 首批敌人。
连续 20 帧实际呈现的画面（场景帧 30,412 至 30,431）中，两名增援跑下升降台。
同路线的 CPU 回放也记录到一名被击败的敌人变成了有 330 点生命的恶魔。

两端在 R100 的 22,144 次玩家更新和 R105 实际读取的 3,192 次输入全部一致。
主角在第 30,708 步死亡，后续预录的 720 条输入未使用。程序到第 31,590 步按测试
上限退出，没有图形错误。该早期版本的回放只验证到主角死亡。

**`eb1f2e98` 版的后续 CPU 测试。** 恶魔的投射物可以打中另外两类敌人。两次回放
分别记录到生命值从 124 降至 104、从 50 降至 30。另两次测试验证了增援从待机直接
出招。这些测试都使用预录输入。

**`49a2f5c4` 版的 R105 战斗。** 两条 CPU 回放都从空存档开始新游戏，在 R100
击败 12 名敌人后经过 R003。两次都打完了 R105 首批敌人，遇到下一批增援。

- 一条路线中，被击败的敌人变成了有 330 点生命的恶魔。主角将它击倒后，它以
  306 点生命开始翻滚起身。第 30,642 步，旧角色退场时仍有 7 个粒子引用它，
  回放停在 `00305B90`。主角还剩 9 点生命。
- 另一条路线中，主角两脚把一名增援敌人的生命从 74 打到 50。第 30,975 步，
  另一名敌人进入反击分支，回放停在 `0023E6B0`。主角还剩 2 点生命。

两次回放都使用录制的手柄输入。上述战斗的图形显示和 R105 后续流程仍待验证。

**随机数修正后从新游戏进入 R105。** `b98f0c21` 版 Windows 程序在隐藏窗口中
静音运行，从空存档开始回放手柄输入。R100 达成击败 12 名敌人的开门条件后，
经过 R003，在第 27,474 步进入 R105。第 27,694 步时玩家还剩 18 点生命。
Direct3D 呈现了 27,542 帧场景和 90 帧视频。R100 记录的 22,144 次玩家更新和
27 次声音等待与 CPU 回放一致，四类图形错误计数均为零。R105 的连续四帧画面
可见玩家、敌人和界面，敌人血条的位置仍需核对。

这次显卡回放在 R105 首次受伤前结束。`920e9b44` 的两条 CPU 路线从空存档开始
新游戏，都运行到第 31,590 步，玩家剩余 6 点生命。R105 开场三名敌人分别在
第 28,099、29,032、29,301 步生命归零，随后都已离场。其中一条路线的金钱从
200 增至 700，随后增至 900。两次完整回放在 R105 的记录都与各自的短回放
逐帧吻合，涵盖敌人状态和资源变化。

`44f6eea2` 的另一条 CPU 路线继续追击最后一名倒地敌人，运行到第 29,590 步。
还有一条路线走到下一组敌人面前，在第 29,987 步踢中敌人时停在 `0020A4E8`。

**早期版本 `73afb2ee` 从新游戏开始的 Direct3D 验证。** Windows 隐藏窗口使用录制的按键静音运行，
经过 R003 进入 R105，在第 28,010 步结束时剩余 7 点生命。Direct3D 呈现了 27,858 帧场景
和 90 帧视频。R100 的 22,555 次玩家更新与 CPU 回放逐项一致，时钟和场景序号均无偏移。
游戏收到的 27 次音频等待结果一致，四类图形错误计数均为零。R105 的四张截图可见玩家、
敌人和界面。地面明暗分界和血条位置仍需核对。本次验证在首次死亡前结束，尚未打通 R105。

**`92b6f6ae` 的回放变化。** 原版用无符号除法选择敌人的恢复动作。修正这一选择后，
同一份新游戏输入从第 3,330 步开始出现 R100 位置差异。下列 R105 成绩只适用于
各自标注的版本。

**`7f7ab543` 从新游戏到 R105 的验证。** 两条 CPU 回放路线都完成了 12 人的开门条件，
在角色更新暂停时确认离开，随后在 R003 运行了 2,785 帧过场。单独关闭重试功能后，
Gene 在第 27,885 步进入 R105，到第 28,010 步仍有 7 点生命。再次回放时，R100 的
22,555 次角色更新全部吻合。延长第一条路线后，角色在第 28,015 步首次失去全部生命。
目前尚未打通 R105。`003585bf` 上的全程 Direct3D 回放在第 22,535 步绘制玩家光效时停止。

**`233c854b` 上的 R100 开门验证。** 两次从新游戏开始的 CPU 回放都击败了开门所需的
12 名敌人，剩余 7 点生命，全程未续关。拾取 2,000 金币后，余额从 900 变为 2,900。
后续路线使用录制的手柄输入，在下一批 7 名敌人出现后穿过大门。靠近出口时又出现
3 名敌人，回放在一次攻击特效调用 `0014FB48` 处停下。同一版本的 Direct3D 回放在
第 12,880 步绘制屏幕扭曲效果时停止。

**修正后的新游戏回放。** 在 `a612eb18` 上，使用录制的手柄输入，R100 在第
20,161 步记录了开门所需 12 人中的第 11 人。到第 23,000 步，Gene 剩下 25 点生命，
全程没有死亡或重试。另一条路线把最后一个目标的生命值从 316 打到 259，随后停在
敌人的反击判断。在 `7eb69a6f` 上，另一条路线完成了 OM323 物件破碎，并在第
18,470 步拾取掉落物，生命值从 10 回到 40。这些 CPU 回放只验证了游戏状态。
当前版本仍需重新验证画面和离开房间的流程。

**Windows 实机从新游戏进入 R105。** 在 `4e4db223` 上，Direct3D 11 隐藏窗口运行
24,592 步，呈现 24,440 帧场景和 90 帧影片。程序经过 R100 和 R003 过场，进入 R105 时
还剩 2 点血。R100 的 19,159 次玩家更新与 CPU 回放逐次一致，时间步和场景编号均无偏移。
27 次声音等待全部吻合，四项图形错误计数为零。连续三帧截图可见人物和界面，地面半透明
轮廓和血条位置仍需核对。并行测试期间 R100 平均每帧循环耗时 74.65 毫秒。实时性能和
战败重试后的画面仍待验证。

**R105 重试后的战斗。** 在 `315c8cc0` 的 CPU 回放中，前三名敌人被击败并退场。
Gene 拾取了 500 金币，余额从 400 增至 900。第三名敌人退场后，Gene 还有 40 点生命。
两条手柄操作路线都接触到了下一组敌人，回放停在 Gene 受击的音效处理环节。
房间通关和重试后的 Windows 画面仍待验证。

**R105 重试后的倒地与起身。** 在 `6492cd5c` 的 CPU 回放中，敌人先眩晕、倒地，随后在
起身时再次被击中。第 27,089 步，Gene 剩 1 点生命，该敌人剩 3 点。将输入延长 1,080 次后，
此前重试后的 2,230 次输入以及记录的玩家和敌人状态都与原回放一致。Gene 在第 27,112 步
死亡。尚未打通 R105，重试后的画面仍待验证。

**R105 受击验证。** 在 `30261be5` 的 CPU 回放中，侧闪接连续出拳在第 25,695 步
触发双倍伤害，敌人血量从 287 降至 281。Gene 在第 26,419 步死亡。另两条路线中，
敌人在受击动作结束时的位移发生变化，后续结果与旧回放出现差异。尚未打通 R105。

**搬运、投掷与拾取金币。** 在 `98b690b3` 上，两条 CPU 回放均在重试后第 26,851 步
拿起同一个道具。第一条路线中，Gene 抛出的道具击中敌人，敌人血量从 74 降至 44。
第二条路线中，Gene 遭到攻击，道具脱手后摔碎。他捡到 200 金币，余额从 400 变为 600。
两条路线都运行到第 27,089 步，Gene 分别剩下 73 和 45 点血，尚未打通 R105。

**重试后移动。** 在 `ebcfda1a` 上，CPU 回放完整执行了重试后的 2,230 步手柄输入，
第 27,089 步仍在 R105，Gene 剩余 87 点血。另一条三角键路线两次打断同一名敌人的攻击，
其血量从 318 降至 306，再降至 282。第二次命中在第 25,327 步停于特效创建，尚未打通房间。

**R105 重试后的战斗。** 在 `4e4db223` 上，两次 CPU 回放都执行了重试后的
1,470 步手柄输入。连续出拳时，Gene 在第 25,980 步血量归零。在开局交手时向右侧闪一次，
到第 26,329 步仍有 16 点血，三名敌人的血量下降。两次回放都经过受击、反击和恢复动作，
均未打通房间。Windows 实机画面的验证范围见上文。

**新游戏经 R003 进入 R105，并验证战败重试。** 在 `ea6e4611` 上，CPU 回放从无存档的新游戏
开始，穿过 R100 的门并选择离开。R003 的 EV02 过场依次走完 28 个镜头。第 24,531 步
R105 开始运行，Gene 剩 2 点血，第 24,602 步阵亡。第二次回放逐步匹配前 24,766 步状态，
随后按下并松开确认键。第 24,859 步继续次数变为 1，Gene 满血回到 R105。全程没有指定
跳房或加载预备存档。这次验证了原生逻辑和绘制指令，尚未验证这条路线的完整画面或
打赢 R105。下方 R101 的存档验证属于另一条路线。

**新游戏路线已打开 R100 的两扇门。** 在 `75d1b533` 上，第 20,055 步登记第 12 次击破，
达到当时的 12/12。第 20,772 步两扇门都转到开启角度，拦路的碰撞三角形也已禁用。
房间的敌人总数已升到 19，还有 7 名存活，Gene 剩 2 HP。CPU 回放的前 20,642 步状态与
此前记录一致，完整执行到第 20,791 步，仍在 R100。上方较新的回放从这里经出口前往 R003。

**另一条路线已验证 R101 存档、重新启动读档和重试。** 在 `6f3503c9` 上，从 R103
预备存档出发，经 R102 返回，用游戏内存档菜单写入记忆卡副本的 2 号槽。重新启动读档后，
第 740 步在 R101 恢复操作，剩 28 HP。两次独立启动的 850 组输入和状态逐步一致。
在 `75d1b533` 上，阵亡后使用原版重试能恢复到 100 HP。短路线和连续路线各自与
此前记录核对了 1,425 步和 10,315 步。该版 Windows 构建和 445 项选定原生测试通过，
另有 20 项可选检查未运行。CPU 回放验证游戏逻辑和绘制命令。持卡敌人战斗和从新游戏
开始的连续通关仍未完成。

**打完 R103 后返回 R101。** 在 `83e685d8` 上，CPU 回放从 R103 预备存档副本开始，
清完三波敌人并击败双 Boss。两名 Boss 分别在第 7,232 和 8,140 步血量归零，
房间在第 7,318 和 8,236 步确认击败。Gene 经 R102 返回，在存档地图选择「继续」，
第 9,512 步在 R101 恢复操作，剩 28 点血，持有 0 张钥匙卡。
复跑的 9,828 组手柄输入和游戏状态、39 次声音退出等待全部一致，六个存档文件均未改变。
该版本 445 项选定原生测试全部通过，另有 20 项可选检查未运行。

**Direct3D 画面验证。** 在 `413e2533` 上，R103 战斗及战后阶段的 8,790 次手柄输入、
8,790 步状态和 13 次声音退出等待均与 CPU 回放一致。实际呈现 8,407 帧场景，
采集 26 对场景和界面合成画面，渲染器未报错。图形检查止于 R103，回程两扇门已通过 CPU 验证。

**独立 Windows 版首次命中。** 在 `bb41ed94` 上，[隐藏窗口键盘检查](tools/hidden-r103.md)
通过「读档」和「继续」加载存档。第 1,648 步按方块键，第 1,659 步命中编号 2 的敌人，
使其血量从 74 降到 71。测试截取了紧接着呈现的后缓冲画面。程序共呈现 1,366 帧场景，
第 1,673 步正常退出。测试使用软件静音和定向窗口消息，实体手柄和外放声音仍需单独验证。

**R103 竞技场、双 Boss 战与重试。** 在 `9c92a18b` 上，从单独准备的 R103 存档打完三波敌人。
房间在第 3,929 步登记第六次击破，第 3,988 步两名 Boss 各以 621 点生命登场。
第 5,715 步的 CPU 记录中，两人分别剩 414 和 347 点生命。Gene 在第 5,846 步倒下。
选择「继续」后，Gene 恢复到 100 点生命，战斗重置。第二次挑战在第 7,121 步进入第二波，
到第 7,139 步的测试上限时 Gene 剩 50 点生命。

CPU 与原生 Direct3D 的 7,139 组手柄输入和游戏状态全部吻合，覆盖重试过程，26 次音频等待一致。
Direct3D 全程未跳绘，实际呈现 6,755 帧场景，渲染器未报错。采集了 24 对场景与界面合成画面。
该版本选中的 445 项原生测试全部通过。后续 `5786108c` 的 CPU 回放推进到第 7,363 步。
这两次较早的回放覆盖了阵亡和重试分支。

**从 R102 双扇门抵达 R103 竞技场。** 从 R102 预备存档开始，Gene 经战斗后以 1 点生命
穿过双扇门。在 `6b6a8043` 的回放中，第 17,391 步按圆圈键走向出口，
在存档地图选择「继续」后，第 17,775 步进入 R103。原生 Direct3D 回放覆盖了
过场和恢复操作，18,821 组输入与状态全部吻合。前段跳过两段绘制，实际呈现
2,797 帧场景，渲染器未报错。

在 `7338623b` 上沿同一路线战败并选择重试，Gene 以 100 点生命重新进入战斗。
CPU 和 Direct3D 回放的 19,388 组输入与状态、58 次音频等待全部匹配。图形回放沿用相同的
跳绘区间，实际呈现 3,363 帧场景，渲染器未报错。该版本选中的 445 项原生测试全部通过。
后续 `8c6db9dc` 的 CPU 回放中，竞技场首次登记击破后启动第二波，21,254 组输入与状态
全部匹配。上面的三波战斗使用更靠后的独立存档。

**R102 预备存档实测。** 在 `7993b4fa` 的原生 CPU 版本上，Gene 以 1 点生命穿过双扇门。
第 16,032 步登记第 6 次击破，第 16,721 步进入 15 号区域，触发开门并生成 5 个新角色。
两扇门经过 50 次更新分开。第 16,975 步，Gene 跨过原有的门碰撞面。
Direct3D 回放的 17,004 组输入与状态全部吻合，前段跳过两段绘制，实际呈现 3,551 帧场景，渲染错误为零。

第 17,423 步按下圆圈键的另一条路线曾在第 17,454 步停在音频调用。
修复 CORE 音频后，`c7406960` 的 CPU 回放也进入 R103，18,853 组输入与状态全部匹配。

在 `0152ab9f` 的隐藏静音 Direct3D 回放中，16,522 组输入和状态全部匹配，
实际呈现 3,069 帧场景，覆盖第 4 到第 6 次击破。同一版本的另一次回放覆盖了开门过场和镜头切回主角的过程，
16,781 组输入和状态全部匹配，实际呈现 758 帧场景。两次回放均跳过前段两段绘制，
渲染器均未报错。该版本通过了本轮选中的 444 项原生测试，另有 20 项可选检查未运行。

**此前的 R100 新游戏实测。** 在 `83e685d8` 上，房间在第 18,454 步登记第 11 次击破，目标为 12 次。
CPU 回放的 19,613 步状态全部一致。Gene 剩 2 点血，最后一名计数敌人剩 50 点血，门仍关闭。
从新游戏出发的路线尚未接上上述预备存档流程。

**较早的 R100 实测。** 在 `bb41ed94` 上，从没有存档的新游戏开始，CPU 回放的 18,500 步状态
和截至第 18,458 步最后一次采样的 16,314 次手柄更新全部匹配。变身敌人在第 17,897 步生命归零，
第 17,973 步房间登记第 10 次击破。剩余两名目标分别有 71 和 74 点生命，Gene 随后阵亡，
门仍关闭。从新游戏连续打到 R103 的路线尚未打通。此版本 445 项选定原生测试全部通过，
另有 20 项可选检查未运行。

**此前的 R100 Direct3D 实测。** 在 `9c233e4f` 上，第 9,448 步登记第 8 次击破，房间计数包含脚本事件。
Direct3D 运行 11,000 步，呈现 10,850 帧场景和 90 帧过场影像。
9,135 次主角更新的状态和时序均与 CPU 记录一致。最后一次检查门状态时，
还有 4 名活跃敌人，两扇门都未打开。Gene 剩 2 点生命。

**R100 新游戏已有四种开场打法击败首名敌人。** 在 `ef6ea67b` 的四条 CPU 回放中，
首名敌人都已生命归零并离场。

| 开场打法 | 敌人生命归零的步数 | 第 5,200 步 Gene 剩余生命 |
| --- | ---: | ---: |
| 连续出拳 | 4,151 | 44 |
| 侧闪接三角键 | 3,838 | 60 |
| 侧闪接方块键 | 4,108 | 37 |
| 反击并利用场景物件造成伤害 | 4,183 | 54 |

第四条路线在第 4,663 步拾取 1,000 G，在第 4,714 步再拾取 200 G，CPU 回放跑到第 7,600 步。
同版 Direct3D 隐藏静音回放跑到第 5,200 步，呈现 5,050 帧场景，3,394 次主角更新
与 CPU 记录一致。连续八帧抓图记录了木箱破碎和敌人倒地。Windows 主程序和两个检查程序
均已从该版本重新构建，1,307 个构建和测试步骤中的 442 项原生测试全部通过。
这组验证覆盖开场战斗，完整房间流程仍待验证。

**R102 预备存档实测。** Gene 踢碎木门后可以看到屋内敌人。`f170ba57` 的 Direct3D
回放与 CPU 运行的 12,210 组输入和状态全部一致。前段跳过两段绘制，实际呈现 1,743 帧场景。
另两条路线跑到第 12,991 步时各记录两次击破。这些较早的路线还没走到双扇门开启。

普通 Windows 程序的实测来自较早的 `12edf864`。当时使用空白测试存档零参数启动，
进入 R100 后通过窗口接收了键盘移动和方块键，共呈现 1,700 帧场景，在第 1,868 步正常关闭。
测试脚本未识别短路线的完成标签，独立检查器随后核验了画面和输入日志。实体手柄和完整清场仍待验证。

下表保留 `0e4b5943` 记录的较早 CPU 实测结果。

| 路线 | CPU 检查程序实测结果 | 尚未完成的部分 |
| --- | --- | --- |
| R100 新游戏 | 跑到第 17,500 步，15,001 次主角更新一致 | Gene 被击败 |
| R101 反击与起身 | 18,929 组输入和状态一致 | 截止时 Gene 剩 11 点生命和一把钥匙 |
| R101 重试 | 20,500 组一致，包括确认重试和重新进入房间 | 重试会重置房间 |
| R102 预备存档 | E2 收益和变身敌人两条路线分别匹配 10,000 和 9,650 组 | 只记录到一次击败，门仍关闭 |
| R102 近身交战 | 第 11,641 步后松开三角键，第 11,738 步计数增至 2，编号 2 的敌人在第 11,780 步离场。第 12,991 步 Gene 剩 36 点生命 | 开门至少需要 6 次击破，还需满足房间和玩家状态条件 |

变身敌人已经使用自己的原版资源执行后撤、恢复、攻击和特效。上述对照采用保留的原生回放。
与 PS2 实机的一致性及跨房间连续流程仍待验证。

Direct3D 回放的 12,991 组输入和状态全部匹配，实际呈现 4,413 帧场景和 186 帧读卡界面，
保存了 18 组世界层和合成层画面。前段跳过两段绘制，最后一段战斗连续绘制。
拖尾深度已保留到像素插值阶段，外观和左下角界面仍需与原版对照。

</details>

测试只把游戏进程的 Windows 会话音量设为 **10%** 并回读。自动化测试从启动时就静音，手动运行游戏时正常出声。
实际听感和实体手柄操作另行验收。

### 构建与运行

准备对应版本的ISO，执行上方构建命令。公共仓库保留自制源码与工具，游戏数据及依赖安装保持本地。
主程序位于 `.work/builds/main/build/windows-native/godhand-windows.exe`；项目根目录放一份ISO，
FFmpeg置于 `.tools/ffmpeg-*/bin/ffmpeg.exe` 即可双击启动，也可显式指定ISO、存档和FFmpeg路径。
WASD移动，Z／C／X／Esc分别对应叉／方块／圆圈／三角，Enter对应Start。退出码4表示尚未接通的
原始调用，当前仍是开发版本。

[详细构建、启动及检查命令](docs/BUILDING.md) · [验收进展](docs/PROGRESS.md) ·
[进度数据](docs/progress.json) · [证据工具](docs/EVIDENCE_TOOLS.md) · [来源与许可](NOTICE.md)

主程序与检查工具分别使用两个固定构建目录，共享缓存。启用认证后的执行文件复用时，每项选中的测试仍实际执行。
`tools/summarize-cpu-frontier.py` 可用一次命令汇总已有阻塞、源码与声音阶段记录，不重跑或自动修改游戏。
`tools/summarize-device-actors.py` 汇总已有成功绘制记录；跳绘计划工具可显式保留必须绘制的区间。
独立 [PS2移植skill](skill/ps2-source-port/SKILL.md) 持续维护。
[较早README及实测记录](https://github.com/idantony/godhand-windows/blob/c320866350a1be981fc5bb9519000331f029be3e/README.md)
保留各自版本；本地提交用于回退，大节点才公开推送。
