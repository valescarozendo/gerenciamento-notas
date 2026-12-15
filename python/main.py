from estudante import Estudante
from gerenciador import GerenciadorNotas


class MenuCLI:
    def __init__(self, gerenciador):
        self.__gerenciador = gerenciador

    def _ler_texto(self, mensagem):
        while True:
            valor = input(mensagem).strip()
            if valor:
                return valor
            print("Entrada vazia. Tente novamente.")

    def _imprimir_tabela(self, estudantes):
        print(f"\n{'Matrícula':<12}{'Nome':<25}{'Notas':<20}{'Média':>7}  Situação")
        print("-" * 78)
        for est in estudantes:
            notas = ", ".join(f"{n:g}" for n in est.notas) or "-"
            media = est.calcular_media()
            media_txt = f"{media:.2f}" if media is not None else "-"
            print(f"{est.matricula:<12}{est.nome[:24]:<25}{notas:<20}{media_txt:>7}  {est.status}")

    def _cadastrar(self):
        print("\n--- Cadastrar estudante ---")
        matricula = self._ler_texto("Matrícula: ")
        nome = self._ler_texto("Nome: ")
        try:
            estudante = self.__gerenciador.cadastrar_estudante(matricula, nome)
            print(f"Estudante cadastrado: {estudante}")
        except ValueError as erro:
            print(f"Erro: {erro}")

    def _registrar_nota(self):
        print("\n--- Registrar nota ---")
        matricula = self._ler_texto("Matrícula do estudante: ")
        estudante = self.__gerenciador.buscar_por_matricula(matricula)

        if estudante is None:
            print("Estudante não encontrado.")
            return
        if estudante.notas_completas:
            print(f"{estudante.nome} já possui as {Estudante.QTD_NOTAS} notas registradas.")
            return

        while not estudante.notas_completas:
            numero = len(estudante.notas) + 1
            entrada = input(
                f"Nota {numero} de {Estudante.QTD_NOTAS} (0 a 10, ENTER para voltar): "
            ).strip()
            if entrada == "":
                break
            try:
                self.__gerenciador.registrar_nota(estudante.matricula, entrada.replace(",", "."))
                print("Nota registrada.")
            except ValueError as erro:
                print(f"Erro: {erro}")

        if estudante.notas_completas:
            self._imprimir_tabela([estudante])

    def _listar(self):
        print("\n--- Todos os estudantes ---")
        estudantes = self.__gerenciador.listar_todos()
        if not estudantes:
            print("Nenhum estudante cadastrado.")
            return
        self._imprimir_tabela(estudantes)
        print(f"\nTotal: {self.__gerenciador.quantidade} estudante(s).")

    def _buscar(self):
        print("\n--- Buscar estudante ---")
        termo = self._ler_texto("Digite a matrícula ou parte do nome: ")
        encontrado = self.__gerenciador.buscar_por_matricula(termo)
        resultados = [encontrado] if encontrado is not None else self.__gerenciador.buscar_por_nome(termo)

        if not resultados:
            print("Nenhum estudante encontrado.")
            return
        self._imprimir_tabela(resultados)

    def executar(self):
        acoes = {
            "1": self._cadastrar,
            "2": self._registrar_nota,
            "3": self._listar,
            "4": self._buscar,
        }
        while True:
            print("\n===== SISTEMA DE GERENCIAMENTO DE NOTAS =====")
            print("1 - Cadastrar estudante")
            print("2 - Registrar nota")
            print("3 - Listar todos os estudantes")
            print("4 - Buscar estudante (matrícula ou nome)")
            print("0 - Sair")

            opcao = input("\nEscolha uma opção: ").strip()
            if opcao == "0":
                print("Encerrando...")
                break

            acao = acoes.get(opcao)
            if acao is None:
                print("Opção inválida. Digite um número de 0 a 4.")
                continue
            acao()


if __name__ == "__main__":
    try:
        MenuCLI(GerenciadorNotas()).executar()
    except KeyboardInterrupt:
        print("\nPrograma encerrado.")