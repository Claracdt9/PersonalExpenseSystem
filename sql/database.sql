drop table if exists budget, spese, categorie;

create table categorie (
                         id_categoria int generated always as identity primary key, 
						 nome varchar (30) not null unique
);

create table spese (
                      data date not null,
                      importo numeric (8,2) not null,
                      id_categoria int not null,
                      descrizione varchar (100),
                      id_spesa int generated always as identity primary key, 
			          foreign key (id_categoria) references categorie(id_categoria),
					  check (importo > 0)
);

create table budget (
                      mese date not null, 
					  importo_budget numeric (8,2) not null,
					  id_categoria int not null,
					  id_budget int generated always as identity primary key,
                      foreign key (id_categoria)  references categorie(id_categoria),
                      unique (mese, id_categoria),
					  check (importo_budget > 0),
					  constraint budget_primo_giorno check ( extract(day from mese)=1 )
);


insert into categorie (nome)
values 
    ('Alimentari'),
    ('Trasporti'),
    ('Università');

insert into spese (data, importo, id_categoria, descrizione)
values
    ('2026-10-02', 25.50, 1, 'Spesa al supermercato'),
    ('2026-10-03', 2.00, 2, 'Biglietto autobus'),
    ('2026-10-05', 25.00, 3, 'Materiale universitario'),
    ('2026-10-10', 42.30, 1, 'Spesa settimanale'),
	('2026-10-10', 45.00, 3, 'Libri universitari'),
    ('2026-10-12', 10.00, 2, 'Trasporto urbano'),
    ('2026-10-15', 35.00, 3, 'Materiale universitario'),
	('2026-10-17', 43.00, 3, 'Libri universitari'),
	('2026-10-18', 32.30, 1, 'Spesa settimanale'),
	('2026-10-27', 67.50, 1, 'Spesa settimanale'),
	('2026-11-02', 12.00, 2, 'Trasporto urbano'),
	('2026-11-11', 8.00, 2, 'Trasporto urbano'),
	('2026-11-15', 57.90, 1, 'Spesa settimanale');
	

insert into budget (mese, importo_budget, id_categoria)
values
    ('2026-10-01', 200.00, 1),
    ('2026-10-01', 50.00, 2),
    ('2026-10-01', 100.00, 3),
    ('2026-11-01', 250.00, 1);


