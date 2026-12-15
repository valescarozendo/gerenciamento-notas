from estudante import Estudante


class GerenciadorNotas:
    def __init__(self):
        self.__estudantes = {}

    @property
    def quantidade(self):
        return len(self.__estudantes)

    def cadastrar_estudante(self, matricula, nome):
        estudante = Estudante(matricula, nome)
        if estudante.matricula in self.__estudantes:
            raise ValueError(f"Já existe um estudante com a matrícula {estudante.matricula}.")

        self.__estudantes[estudante.matricula] = estudante
        return estudante

    def buscar_por_matricula(self, matricula):
        return self.__estudantes.get(str(matricula).strip())

    def buscar_por_nome(self, trecho):
        termo = trecho.strip().lower()
        if not termo:
            return []

        encontrados = [
            est for est in self.__estudantes.values()
            if termo in est.nome.lower()
        ]
        return sorted(encontrados, key=lambda est: est.nome.lower())

    def registrar_nota(self, matricula, nota):
        estudante = self.buscar_por_matricula(matricula)
        if estudante is None:
            raise ValueError(f"Estudante com matrícula {matricula} não encontrado.")

        estudante.registrar_nota(nota)
        return estudante

    def listar_todos(self):
        return sorted(self.__estudantes.values(), key=lambda est: est.nome.lower())