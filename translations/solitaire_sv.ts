<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="sv_SE">
<context>
    <name>GameStatusBar</name>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="670"/>
        <source>Score: %1</source>
        <translation>Poäng: %1</translation>
    </message>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="671"/>
        <source>Moves: %1</source>
        <translation>Drag: %1</translation>
    </message>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="672"/>
        <source>Stock: %1</source>
        <translation>Kortlek: %1</translation>
    </message>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="676"/>
        <source>Playing</source>
        <translation>Pågår</translation>
    </message>
    <message>
        <source>GAME OVER</source>
        <translation type="vanished">SPEL SLUT</translation>
    </message>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="674"/>
        <source>Won</source>
        <translation>Vinst</translation>
    </message>
    <message>
        <source>Click stock or draw</source>
        <translation type="vanished">Klicka på kortleken eller dra</translation>
    </message>
    <message>
        <source>Recycle waste to stock</source>
        <translation type="vanished">Återanvänd svinsten till kortleken</translation>
    </message>
</context>
<context>
    <name>GameWindow</name>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="880"/>
        <location filename="../src/gui/GameWindow.cpp" line="1351"/>
        <source>&amp;File</source>
        <translation>&amp;Fil</translation>
    </message>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="910"/>
        <location filename="../src/gui/GameWindow.cpp" line="1363"/>
        <source>S&amp;top Win Animation</source>
        <translation>Avbryt vinstanimation</translation>
    </message>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="1246"/>
        <source>Reset Statistics</source>
        <translation>Återställ statistik</translation>
    </message>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="1247"/>
        <source>Are you sure you want to reset all statistics?</source>
        <translation>Är du säker på att du vill återställa all statistik?</translation>
    </message>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="1252"/>
        <source>Reset</source>
        <translation>Nollställ</translation>
    </message>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="1253"/>
        <source>Cancel</source>
        <translation>Avbryt</translation>
    </message>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="1276"/>
        <source>&lt;h2&gt;Solitaire Rules&lt;/h2&gt;&lt;p&gt;&lt;b&gt;Goal:&lt;/b&gt; Move all cards to the four foundation piles (Ace→King, same suit).&lt;/p&gt;&lt;p&gt;&lt;b&gt;Draw mode:&lt;/b&gt; Click stock to draw 1 or 3 cards (fan visible top 3). Recycle waste when stock empty.&lt;/p&gt;&lt;p&gt;&lt;b&gt;Tableau:&lt;/b&gt; Build down in alternating colors. Empty columns accept any King. Flip hidden cards face-up.&lt;/p&gt;&lt;p&gt;&lt;b&gt;Foundation:&lt;/b&gt; Only top card of waste/tableau/double-clicked pile may move. Foundation cards may be returned to tableau.&lt;/p&gt;&lt;p&gt;&lt;b&gt;Undo:&lt;/b&gt; Reverses last move (blocked after winning). Ctrl+Z or menu.&lt;/p&gt;&lt;p&gt;&lt;b&gt;Scaling:&lt;/b&gt; 5 exact scales (1.0–3.0, step 0.5). View menu or Ctrl+scroll. ScrollArea supports pan.&lt;/p&gt;&lt;p&gt;&lt;b&gt;Card Back:&lt;/b&gt; 4 pixel-art back themes. Select via menu, persisted in settings.&lt;/p&gt;&lt;p&gt;&lt;b&gt;Statistics:&lt;/b&gt; Games played/won, win rate, best time/score, current game score/time. Reset via dialog.&lt;/p&gt;&lt;p&gt;&lt;b&gt;Win animation:&lt;/b&gt; Bouncing card sprites on completion. Click canvas or press Esc to stop.&lt;/p&gt;&lt;p&gt;&lt;b&gt;Keyboard:&lt;/b&gt; Ctrl+N (draw 1), Ctrl+Shift+N (draw 3), Ctrl+Z (undo), Space (draw), Esc (stop animation/drag).&lt;/p&gt;&lt;p&gt;&lt;b&gt;Scoring:&lt;/b&gt; Draw from stock 0 points, recycle non-empty waste to empty stock -20, waste to tableau +5, tableau to tableau 0, one card to foundation +10, foundation to tableau -15, reveal face-down card +5, undo restores previous score and move count.&lt;/p&gt;</source>
        <translation>&lt;h2&gt;Regler för harpan&lt;/h2&gt;&lt;p&gt;&lt;b&gt;Mål:&lt;/b&gt; Flytta alla kort till de fyra grundhögarna (ess till kung, i samma färg).&lt;/p&gt;&lt;p&gt;&lt;b&gt;Dra-läge:&lt;/b&gt; Klicka på talongen för att dra 1 eller 3 kort. De upp till tre senast dragna korten visas i solfjäder. Vänd tillbaka kasthögen till talongen när den är tom.&lt;/p&gt;&lt;p&gt;&lt;b&gt;Spelplan:&lt;/b&gt; Bygg nedåt med växlande färger. Tomma kolumner kan fyllas med valfri kung. Vänd dolda kort med framsidan uppåt.&lt;/p&gt;&lt;p&gt;&lt;b&gt;Grundhögar:&lt;/b&gt; Endast det översta kortet i kasthögen, på spelplanen eller i den dubbelklickade högen får flyttas. Kort från grundhögarna kan flyttas tillbaka till spelplanen.&lt;/p&gt;&lt;p&gt;&lt;b&gt;Ångra:&lt;/b&gt; Ångrar det senaste draget (kan inte användas efter vinst). Ctrl+Z eller menyn.&lt;/p&gt;&lt;p&gt;&lt;b&gt;Skalning:&lt;/b&gt; 5 fasta skalor (1,0–3,0 i steg om 0,5). Använd menyn Visa eller Ctrl+scrollning. Rullningsområdet stöder panorering.&lt;/p&gt;&lt;p&gt;&lt;b&gt;Kortbaksida:&lt;/b&gt; 4 teman med pixelgrafik. Välj via menyn; valet sparas i inställningarna.&lt;/p&gt;&lt;p&gt;&lt;b&gt;Statistik:&lt;/b&gt; Spelade/vunna spel, vinstfrekvens, bästa tid/poäng samt aktuell poäng/tid. Nollställ via dialogrutan.&lt;/p&gt;&lt;p&gt;&lt;b&gt;Vinstanimation:&lt;/b&gt; Kortbilder studsar när spelet är vunnet. Klicka på spelplanen eller tryck Esc för att stoppa.&lt;/p&gt;&lt;p&gt;&lt;b&gt;Tangentbord:&lt;/b&gt; Ctrl+N (dra 1), Ctrl+Skift+N (dra 3), Ctrl+Z (ångra), blanksteg (dra), Esc (stoppa animation/pågående dragning).&lt;/p&gt;&lt;p&gt;&lt;b&gt;Poäng:&lt;/b&gt; Att dra från talongen: 0 poäng. Att vända tillbaka en icke-tom kasthög till en tom talong: -20. Från kasthög till spelplan: +5. Från spelplan till spelplan: 0. Ett kort till grundhög: +10. Från grundhög till spelplan: -15. Att avslöja ett dolt kort: +5. Ångra återställer tidigare poäng och dragantal.&lt;/p&gt;</translation>
    </message>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="1276"/>
        <source>Help</source>
        <translation>Hjälp</translation>
    </message>
    <message>
        <source>Solitaire Help</source>
        <translation type="vanished">Solitaire-hjälp</translation>
    </message>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="823"/>
        <location filename="../src/gui/GameWindow.cpp" line="1343"/>
        <source>Solitaire</source>
        <translation>Harpan</translation>
    </message>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="953"/>
        <location filename="../src/gui/GameWindow.cpp" line="1356"/>
        <source>Card Back</source>
        <translation>Kortbaksid</translation>
    </message>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="1280"/>
        <source>&lt;h2&gt;Harpan / Solitaire&lt;/h2&gt;&lt;p&gt;Classic Klondike Solitaire with pixel-art card assets and win animation.&lt;/p&gt;&lt;p&gt;Draw 3 or 1, undo, stats tracking, 5 scales, 4 card back themes.&lt;/p&gt;&lt;p&gt;Original pixel card assets, no MS copy. Built with C++20 and Qt6 Widgets.&lt;/p&gt;</source>
        <translation>&lt;h2&gt;Harpan / Solitaire&lt;/h2&gt;&lt;p&gt;Klassisk patiens av typen Klondike med kortgrafik i pixelstil och vinstanimation.&lt;/p&gt;&lt;p&gt;Dra 3 eller 1 kort, ångra drag, följ statistik, välj bland 5 skalor och 4 teman för kortbaksidor.&lt;/p&gt;&lt;p&gt;Originalgrafik för pixelkorten, inga kopior från Microsoft. Byggt med C++20 och Qt6 Widgets.&lt;/p&gt;</translation>
    </message>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="1286"/>
        <source>About</source>
        <translation>Om</translation>
    </message>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="905"/>
        <location filename="../src/gui/GameWindow.cpp" line="1352"/>
        <source>&amp;Game</source>
        <translation>&amp;Spel</translation>
    </message>
    <message>
        <source>&amp;New Game (Draw 1)</source>
        <translation type="vanished">&amp;Nytt spel (dra 1)</translation>
    </message>
    <message>
        <source>New &amp;Game (Draw 3)</source>
        <translation type="vanished">Nytt s&amp;pel (dra 3)</translation>
    </message>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="892"/>
        <location filename="../src/gui/GameWindow.cpp" line="1360"/>
        <source>&amp;Undo</source>
        <translation>&amp;Ångra</translation>
    </message>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="907"/>
        <location filename="../src/gui/GameWindow.cpp" line="1362"/>
        <source>&amp;Statistics</source>
        <translation>&amp;Statistik</translation>
    </message>
    <message>
        <source>&amp;Draw</source>
        <translation type="vanished">&amp;Dra</translation>
    </message>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="899"/>
        <location filename="../src/gui/GameWindow.cpp" line="1361"/>
        <source>E&amp;xit</source>
        <translation>A&amp;vsluta</translation>
    </message>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="942"/>
        <location filename="../src/gui/GameWindow.cpp" line="1355"/>
        <source>&amp;Language</source>
        <translation>&amp;Språk</translation>
    </message>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="944"/>
        <location filename="../src/gui/GameWindow.cpp" line="1366"/>
        <source>English</source>
        <translation>Engelska</translation>
    </message>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="946"/>
        <location filename="../src/gui/GameWindow.cpp" line="1367"/>
        <source>Svenska</source>
        <translation>Svenska</translation>
    </message>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="932"/>
        <location filename="../src/gui/GameWindow.cpp" line="1354"/>
        <source>&amp;Help</source>
        <translation>&amp;Hjälp</translation>
    </message>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="882"/>
        <location filename="../src/gui/GameWindow.cpp" line="1358"/>
        <source>New Game (Draw 1)</source>
        <translation>Nytt spel (dra 1)</translation>
    </message>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="887"/>
        <location filename="../src/gui/GameWindow.cpp" line="1359"/>
        <source>New Game (Draw 3)</source>
        <translation>Nytt spel (dra 3)</translation>
    </message>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="915"/>
        <location filename="../src/gui/GameWindow.cpp" line="1353"/>
        <source>&amp;View</source>
        <translation>&amp;Visa</translation>
    </message>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="921"/>
        <location filename="../src/gui/GameWindow.cpp" line="1376"/>
        <source>Scale %1</source>
        <translation>Skala %1</translation>
    </message>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="934"/>
        <location filename="../src/gui/GameWindow.cpp" line="1364"/>
        <source>&amp;Rules</source>
        <translation>&amp;Regler</translation>
    </message>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="937"/>
        <location filename="../src/gui/GameWindow.cpp" line="1365"/>
        <source>&amp;About</source>
        <translation>&amp;Om</translation>
    </message>
    <message>
        <source>Solitaire — Klondike Card Game
Qt6 C++20.

Click stock to draw. Drag cards to move.
Double-click to auto-move to foundation.
Ctrl+Z undo. Ctrl+N new game. Ctrl+wheel zoom.</source>
        <translation type="vanished">Solitaire — Klondike Kortspel
Qt6 C++20.

Klicka kortlek för att dra. Dra kort för att flytta.
Dubbelklicka för att auto-flytta till grundstapel.
Ctrl+Z ångra. Ctrl+N nytt spel. Ctrl+hjul zooma.</translation>
    </message>
    <message>
        <source>About Solitaire</source>
        <translation type="vanished">Om Solitaire</translation>
    </message>
    <message>
        <source>Klondike Solitaire Rules</source>
        <translation type="vanished">Klondike Solitaire-regler</translation>
    </message>
    <message>
        <source>Goal:</source>
        <translation type="vanished">Mål:</translation>
    </message>
    <message>
        <source>Move all 52 cards to four foundations, Ace to King by suit.</source>
        <translation type="vanished">Flytta alla 52 kort till fyra grundstapel, Ess till Kung i samma färg.</translation>
    </message>
    <message>
        <source>Tableau:</source>
        <translation type="vanished">Kö:</translation>
    </message>
    <message>
        <source>Build down, alternating colors. Kings on empty columns.</source>
        <translation type="vanished">Bygg nedåt, växl färger. Kungar på tomma kolumner.</translation>
    </message>
    <message>
        <source>Stock:</source>
        <translation type="vanished">Kortlek:</translation>
    </message>
    <message>
        <source>Click to draw. When empty, click to recycle.</source>
        <translation type="vanished">Klicka för att dra. När tom, klicka för att återanvända.</translation>
    </message>
    <message>
        <source>Scoring:</source>
        <translation type="vanished">Poängsättning:</translation>
    </message>
    <message>
        <source>Foundation +10, Waste to Tableau +5, Flip +5, Recycle -20, Foundation to Tableau -15, Undo 0.&lt;/p&gt;</source>
        <translation type="vanished">Grundstapel +10, Avfall till Kö +5, Vänd +5, Återanvänd -20, Grundstapel till Kö -15, Ångra 0.&lt;/p&gt;</translation>
    </message>
    <message>
        <source>Rules</source>
        <translation type="vanished">Regler</translation>
    </message>
    <message>
        <source>You Win!</source>
        <translation type="vanished">Du vann!</translation>
    </message>
    <message>
        <source>Harpan</source>
        <translation type="vanished">Harpan</translation>
    </message>
    <message>
        <source>&amp;Card Back</source>
        <translation type="vanished">&amp;Kortbaksida</translation>
    </message>
    <message>
        <source>&amp;Card Back (%1)</source>
        <translation type="vanished">&amp;Kortbaksida (%1)</translation>
    </message>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="46"/>
        <source>Midnight Orrery</source>
        <translation>Midnattsobservatoriet</translation>
    </message>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="47"/>
        <source>Tide Loom</source>
        <translation>Tidvattenväven</translation>
    </message>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="48"/>
        <source>Firefly Switchboard</source>
        <translation>Eldflugornas kopplingsbord</translation>
    </message>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="49"/>
        <source>Glasshouse After Rain</source>
        <translation>Växthuset efter regnet</translation>
    </message>
    <message>
        <source>Reset statistics…</source>
        <translation type="vanished">Nollställ statistik…</translation>
    </message>
    <message>
        <source>Reset all game statistics?</source>
        <translation type="vanished">Nollställ all spelstatistik?</translation>
    </message>
    <message>
        <source>This will reset games played, wins, best time, and best score. The current game and timer are preserved.</source>
        <translation type="vanished">Detta kommer att nollställa antal spelade spel, vunna, bästa tid och bästa poäng. Det aktiva spelet och tidtagaren behålls.</translation>
    </message>
</context>
<context>
    <name>StatsDialog</name>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="691"/>
        <location filename="../src/gui/GameWindow.cpp" line="746"/>
        <source>Statistics</source>
        <translation>Statistik</translation>
    </message>
    <message>
        <source>Game Statistics</source>
        <translation type="vanished">Spelstatistik</translation>
    </message>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="705"/>
        <location filename="../src/gui/GameWindow.cpp" line="748"/>
        <source>Close</source>
        <translation>Stäng</translation>
    </message>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="707"/>
        <source>Games played:</source>
        <translation>Spel spelade:</translation>
    </message>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="708"/>
        <source>Games won:</source>
        <translation>Spel vunna:</translation>
    </message>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="709"/>
        <source>Win rate:</source>
        <translation>Vinstfrekvens:</translation>
    </message>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="710"/>
        <source>Best time:</source>
        <translation>Bästa tid:</translation>
    </message>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="711"/>
        <source>Best score:</source>
        <translation>Bästa poäng:</translation>
    </message>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="712"/>
        <source>Current score:</source>
        <translation>Aktuell poäng:</translation>
    </message>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="713"/>
        <source>Current time:</source>
        <translation>Aktuell tid:</translation>
    </message>
    <message>
        <source>Statistik</source>
        <translation type="vanished">Statistik</translation>
    </message>
    <message>
        <source>Nollställ statistik…</source>
        <translation type="vanished">Nollställ statistik…</translation>
    </message>
    <message>
        <source>Stäng</source>
        <translation type="vanished">Stäng</translation>
    </message>
    <message>
        <location filename="../src/gui/GameWindow.cpp" line="704"/>
        <location filename="../src/gui/GameWindow.cpp" line="747"/>
        <source>Reset statistics…</source>
        <translation>Nollställ statistik…</translation>
    </message>
</context>
</TS>
