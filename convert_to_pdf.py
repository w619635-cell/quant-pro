from fpdf import FPDF
from fpdf.enums import XPos, YPos

class ContractPDF(FPDF):
    pass

pdf = ContractPDF()
pdf.add_page()
pdf.set_auto_page_break(auto=True, margin=15)
pdf.set_left_margin(20)
pdf.set_right_margin(20)

pdf.set_font('Helvetica', 'B', 16)
pdf.cell(0, 10, 'CONTRACT DE COMODAT', new_x=XPos.CENTER, new_y=YPos.NEXT, align='C')
pdf.ln(5)

pdf.set_font('Helvetica', '', 10)

sections = [
    ('PARTILE CONTRACTANTE', ''),
    ('COMODANT (Proprietar):', 'Domnul/Doamna MARIO-MIHAEL BARBA, cetatean roman, domiciliat in Sat Plopsoru, Comuna Daia, Strada Gutuiului, Nr. 12, Judetul Giurgiu, identificat cu C.I. seria GG nr. 523658, eliberat de SPCLEP Giurgiu la data de 16.07.2020, CNP 19560619520026, in calitate de COMODANT (proprietarul bunului).'),
    ('', ''),
    ('COMODATAR (Chirias):', 'Societatea M&N INVESTMENT TITANS S.R.L., entitate infiintata in conformitate cu legile din Romania, cu sediul social in Sat Plopsoru, Comuna Daia, Strada Gutuiului, Nr. 47, Judetul Giurgiu, inregistrata la Oficiul Registrului Comertului sub nr. J52/934/20.11.2020, Cod Unic de Inregistrare (CUI) nr. RO 43363743, cont bancar RO03BACX0000002660722000 deschis la UniCredit Bank, reprezentata prin Domnul Mario-Mihael Barba, in calitate de COMODATAR, in calitate de COMODATAR (chiriasul bunului).'),
    ('', ''),
    ('OBIECTUL CONTRACTULUI', ''),
    ('Art. 1.', '(1) Comodantul se obliga sa puna la dispozitia comodatarului, spre folosinta gratuita, website-ul _____________________, in scopul folosirii acestuia ca instrument de incasare a platilor online. (2) Bunul descris la alin. (1) va fi predat comodatarului in stare de functionare la data incheierii prezentului contract.'),
    ('', ''),
    ('OBLIGATIILE COMODATARULUI', ''),
    ('Art. 2.', 'Comodatarul are urmatoarele obligatii:'),
    ('', 'a) sa ingrijeasca bunul pus la dispozitie ca un bun proprietar, incalcarea acestei obligatii implicand raspunderea comodatarului conform dispozitiilor legii civile;'),
    ('', 'b) sa asigure pastrarea destinatiei bunului asa cum a fost ea prevazuta prin prezentul contract;'),
    ('', 'c) sa suporte toate cheltuielile pe care le implica folosinta bunului, inclusiv reparatiile curente ale acestuia, fara a avea dreptul sa ceara despagubiri pentru aceasta de la proprietarul comodant;'),
    ('', 'd) sa suporte toate cheltuielile legate de imbunatatirile pe care le va efectua bunului cu acordul proprietarului, fara a avea dreptul sa ceara restituirea acestor sume, tinand cont ca aceste cheltuieli vor fi asimilate cheltuielilor voluptuare;'),
    ('', 'e) sa asigure bunul contra tuturor riscurilor majore care il pot afecta;'),
    ('', 'f) sa nu instraineze dreptul de folosinta asupra bunului in nicio forma (inchiriere, asociere in participatiune, etc.) fara acordul scris al proprietarului cu indicarea beneficiarului;'),
    ('', 'g) sa raspunda pentru orice deteriorare produsa bunului prin fapta sa sau prin fapta tertilor care au folosit bunul cu acordul sau fara acordul proprietarului, fara a putea opune proprietarului fapta tertului;'),
    ('', 'h) sa raspunda pentru folosirea bunului imobil pentru alta destinatie decat cea de sediu social sau pentru intarzierea predarii bunului imobil la termenul prevazut in contract;'),
    ('', 'i) sa restituie bunul in starea in care se gaseste la data incetarii contractului, fara a putea opune niciun drept de retentie proprietarului in legatura cu eventualele cheltuieli de intretinere sau imbunatatirile efectuate pe parcursul derularii contractului.'),
    ('', ''),
    ('OBLIGATIILE COMODANTULUI', ''),
    ('Art. 3.', 'Comodantul are urmatoarele obligatii:'),
    ('', 'a) sa predea bunul la data incheierii contractului in starea in care se gaseste la aceasta data;'),
    ('', 'b) sa despagubeasca pe comodatar in cazul in care acesta sufera unele prejudicii cauzate de viciile aparente sau ascunse ale lucrului folosit conform destinatiei, in cazul in care folosinta bunului de catre comodatar a fost stanjenita de catre un tert caruia comodantul i-a transmis dreptul de proprietate sau in cazul in care comodantul reduce preavizul acordat comodatarului in caz de reziliere a contractului.'),
    ('', ''),
    ('TERMENUL CONTRACTULUI', ''),
    ('Art. 4.', '(1) Prezentul contract se incheie pe durata de 3 (trei) ani, incepand cu data incheierii prezentului contract. (2) La expirarea termenului prevazut la alin. (1), contractul inceteaza de drept, fara a fi necesara notificarea prealabila.'),
    ('', ''),
    ('INCETAREA CONTRACTULUI', ''),
    ('Art. 5.', '(1) Efectele prezentului contract se sting prin ajungerea la termen. (2) Contractul poate fi reziliat pentru neindeplinirea grava, nejustificata si repetata a obligatiilor comodatarului sau prin acordul scris al partilor. (3) In caz de reziliere, comodantul este obligat sa acorde comodatarului un preaviz de 5 (cinci) zile pentru a elibera bunul imobil ce face obiectul prezentului contract, preaviz ce nu poate fi micsorat in mod unilateral de catre comodant.'),
    ('', ''),
    ('LITIGII', ''),
    ('Art. 6.', '(1) Orice neintelegere dintre parti legata de indeplinirea obligatiilor ce rezulta din prezentul contract se va rezolva pe cale amiabila. (2) In ipoteza in care acest lucru nu este posibil, aceste litigii sunt de competenta instantei judecatoresti de la sediul comodantului.'),
    ('', ''),
    ('FORTA MAJORA', ''),
    ('Art. 7.', 'Forta majora, asa cum este aceasta definita in dreptul nostru, exonereaza partile de obligatiile avute in perioada in care evenimentul respectiv isi produce efectele.'),
    ('', ''),
    ('DISPOZITII FINALE', ''),
    ('Art. 8.', '(1) Prezentul contract reprezinta intreaga intelegere intre parti si inlocuieste orice acord anterior referitor la obiectul prezentului contract. (2) Orice modificare a prezentului contract va fi valabila doar daca este efectuata in scris si semnata de ambele parti. (3) Prezentul contract este guvernat de legislatia romana in vigoare.'),
    ('', ''),
    ('', 'Prezentul contract s-a incheiat astazi, _______________, in 2 (doua) exemplare originale, cate unul pentru fiecare parte contractanta.'),
    ('', ''),
    ('', 'COMODANT:'),
    ('', 'Mario-Mihael Barbu'),
    ('', 'Semnatura: _______________'),
    ('', ''),
    ('', 'COMODATAR:'),
    ('', 'M&N INVESTMENT TITANS S.R.L.'),
    ('', 'Reprezentant legal: Mario-Mihael Barbu'),
    ('', 'Semnatura: _______________'),
]

for title, content in sections:
    if title:
        pdf.set_font('Helvetica', 'B', 11)
        pdf.cell(0, 6, title, new_x=XPos.LMARGIN, new_y=YPos.NEXT)
        pdf.ln(2)
    if content:
        pdf.set_font('Helvetica', '', 10)
        if content.startswith('a)') or content.startswith('b)') or content.startswith('c)') or content.startswith('d)') or content.startswith('e)') or content.startswith('f)') or content.startswith('g)') or content.startswith('h)') or content.startswith('i)'):
            pdf.cell(10)
            pdf.multi_cell(0, 5, content)
        else:
            pdf.multi_cell(0, 5, content)
        pdf.ln(1)

pdf.output('/Users/macbook/Downloads/FinceptTerminal-4.0.2/Contract_Comodat_Clean.pdf')
print("PDF creat cu succes: Contract_Comodat_Clean.pdf")